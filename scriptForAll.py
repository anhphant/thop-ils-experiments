import subprocess
import os

type = "opt14-x2randsampk5"  # Example type, change as needed
file = "F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/sourcecode"
compile_result = subprocess.run(["g++", file + "/" + type +  "/ils_main.cpp", "-o", file + "/" + type + "/output/ils_main.exe"])
if compile_result.returncode == 0:
    run_result = subprocess.run([file + "/" + type + "/output/ils_main.exe"])
else:
    print("Failed to compile the C++ code!" + "ils_main.cpp")

def compile(s):
    file = "F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/sourcecode/"
    compile_result = subprocess.run(["g++", file + s + ".cpp", "-o", file + "output" + s + ".exe"])
    if compile_result.returncode == 0:
        run_result = subprocess.run([file + "output" + s + ".exe"])
    else:
        print("Failed to compile the C++ code!" + s)

compile("runcodeScript")

# subprocess.run(["python", "instructionListGenerator.py"])
# subprocess.run(["python", "script3.py"])
