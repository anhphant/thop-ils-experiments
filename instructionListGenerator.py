import os
import argparse
import shlex
from pathlib import Path

# Giá trị mặc định
typecode = "opt14-x2randsampk5"
typetime = 100
seeds = [18089, 10333, 20063, 16981, 12589, 24091, 26953]

# === Tính thời gian cho từng nhóm ===
def get_time(filename, group):
    try:
        parts = filename.split('_')
        val = int(parts[1])
    except (IndexError, ValueError):
        return 0

    if group == "a280": val = (val * 280 + 9) // 10
    elif group == "dsj1000": val = (val * 1000 + 9) // 10
    elif group == "eil51": val = (val * 51 + 9) // 10
    elif group == "pr107": val = (val * 107 + 9) // 10
    val = (val * typetime) // 100
    return val

# === Xử lý 1 nhóm dữ liệu ===
def process_group(group, output_file):
    base_dir = Path(f"F:/TranLeAnhPha/Storage/Areas/PhD/ThOP")
    list_file = base_dir / f"newTestCases/txtFileList/{group}.txt"

    if not list_file.exists():
        print(f"[!] Không tìm thấy file: {list_file}")
        exit(1)

    result_group_dir = base_dir / f"results/{typecode}/{typetime}/{group}"
    result_group_dir.mkdir(parents=True, exist_ok=True)

    with open(list_file, "r") as f:
        for line in f:
            s = line.strip()
            if not s:
                continue

            test_folder = result_group_dir / s
            test_folder.mkdir(parents=True, exist_ok=True)

            for seed in seeds:
                output_name = f"{s[:-4]}{seed}.thop"

                exe_file = base_dir / f"sourcecode/{typecode}/output/ils_main.exe"
                input_file = base_dir / f"newTestCases/{group}-thop/{s}"
                output_file_path = test_folder / output_name

                run_time = get_time(s, group)

                command = f"{exe_file} --inputfile {input_file} --seed {seed} --time {run_time} --outputfile {output_file_path}"

                print(f"[+] Generated: {command}")
                output_file.write(command + "\n")

# === main ===
def main():
    global typecode, typetime
    parser = argparse.ArgumentParser()
    parser.add_argument("--algo", type=str, help="Tên thuật toán")
    parser.add_argument("--ptime", type=int, help="Thời gian tỉ lệ %")
    args = parser.parse_args()

    if args.algo:
        typecode = args.algo
    if args.ptime:
        typetime = args.ptime

    # File output instruction
    instr_path = Path(f"F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/sourcecode/instructionList.txt")
    instr_path.parent.mkdir(parents=True, exist_ok=True)

    result_root = Path(f"F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/results/{typecode}/{typetime}")
    result_root.mkdir(parents=True, exist_ok=True)

    # with open(instr_path, "w") as f:
    #     for group in ["a280", "dsj1000", "eil51", "pr107"]:
    #         process_group(group, f)

    with open(instr_path, "w") as f:
        # list : ["eil51", "a280", "dsj1000", "pr107"]  
        for group in ["eil51", "dsj1000", "a280", "pr107"]:
            process_group(group, f)

if __name__ == "__main__":
    main()
