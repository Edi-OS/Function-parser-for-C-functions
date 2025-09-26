import os
import re
import argparse
import json
from pathlib import Path
from os.path import join

def pathfinder(dirpath: str):
    fisierec = []
    for root, _, filenames in os.walk(dirpath):
        for file in filenames:
            if file.lower().endswith(".c"):
                fisierec.append(join(root, file))
    return fisierec

def filereader(file_path: str):
    with open(file_path, "r", encoding="utf-8", errors="ignore") as f:
        code = f.read()
    return code

def clean_code(code: str) -> str:
    code = re.sub(r'//.*', '', code)
    code = re.sub(r'/\*.*?\*/', '', code, flags=re.DOTALL)   
    code = re.sub(r'^[ \t]*#.*$', '', code, flags=re.MULTILINE)
    return code

def parse_functions(code: str):
    results = []

    
    func_pattern = re.compile(r'^\s*'r'([_a-zA-Z][\w\s\*\d]*?)'r'\s+'r'([_a-zA-Z]\w*)'r'\s*\(([^)]*)\)\s*'r'(?:\{|\;)',re.MULTILINE)
    code = clean_code(code)
    matches = func_pattern.finditer(code)

    for match in matches:
        return_type = " ".join(match.group(1).split())  
        func_name   = match.group(2).strip()
        params_str  = match.group(3).strip()

        params = []
        if params_str and params_str != "void":
            for p in params_str.split(","):
                p = p.strip()
                
                param_match = re.match(
                    r'([_a-zA-Z][\w\s\*]*?)\s+([_a-zA-Z]\w*)$', p
                )
                if param_match:
                    params.append({
                        "type": " ".join(param_match.group(1).split()),
                        "name": param_match.group(2).strip()
                    })
                else:
                    
                    params.append({"raw": p})

        results.append({
            "return_type": return_type,
            "name": func_name,
            "params": params
        })

    return results


def main():
    pars = argparse.ArgumentParser()
    pars.add_argument("path", type=os.path.abspath)
    pars.add_argument("name", type=int)
    pars.add_argument("argumente", type=int)
    pars.add_argument("returntype", type=int)
    pars.add_argument("-o", "--output", type=str, default="functions.json")

    arg = pars.parse_args()
    dir_path = arg.path
    name_flag = bool(arg.name)
    args_flag = bool(arg.argumente)
    return_flag = bool(arg.returntype)

    output_dir = Path(__file__).parent / "output"
    output_dir.mkdir(exist_ok=True)

    output_file = output_dir / arg.output

    c_files = pathfinder(dir_path)
    all_results = []

    for f in c_files:
        cod_fisiere = filereader(f)
        func_list = parse_functions(cod_fisiere)

        file_entry = {"file": f, "functions": []}

        for func in func_list:
            func_entry = {}
            if return_flag:
                func_entry["return_type"] = func["return_type"]
            if name_flag:
                func_entry["name"] = func["name"]
            if args_flag:
                func_entry["params"] = func["params"] if func["params"] else []

            file_entry["functions"].append(func_entry)

        all_results.append(file_entry)

    with open(output_file, "w", encoding="utf-8") as out:
        json.dump(all_results, out, indent=4, ensure_ascii=False)

    print(f"[OK] Rezultatele au fost salvate in: {output_file}")


if __name__ == '__main__':
    main()
