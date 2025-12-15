import os

def list_all_files(folder_path):
    for root, dirs, files in os.walk(folder_path):
        for file in files:
            print(file)

# 📂 Thay đường dẫn dưới đây bằng thư mục bạn muốn liệt kê
folder = 'txtFileList.txt'
list_all_files("F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/acoplusplus_thop/instances/dsj1000-thop")
