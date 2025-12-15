import subprocess
import os
import matplotlib.pyplot as plt
import numpy as np
import argparse
import shlex
from pathlib import Path
from concurrent.futures import ProcessPoolExecutor, wait, FIRST_COMPLETED, as_completed
from concurrent.futures import ThreadPoolExecutor, wait, FIRST_COMPLETED
import subprocess
import threading
import sys
import time
import multiprocessing as mp
from multiprocessing import Queue, Process
import ipywidgets as widgets
from IPython.display import display
import networkx as nx

def drawing(input_file, outputfile):
    def read_coordinates_from_file(filename):
        """Đọc tọa độ từ file và trả về dictionary tọa độ"""
        coordinates = {}
        reading_coords = False
        
        with open(filename, 'r') as f:
            for line in f:
                line = line.strip()
                
                # Bắt đầu đọc khi gặp section tọa độ
                if line == "NODE_COORD_SECTION  (INDEX, X, Y):":
                    reading_coords = True
                    continue
                    
                # Dừng đọc nếu gặp section mới
                if reading_coords and line == "ITEMS SECTION    (INDEX, PROFIT, WEIGHT, ASSIGNED NODE NUMBER):":
                    break
                    
                # Xử lý dòng tọa độ
                if reading_coords and line:
                    parts = line.split()
                    if len(parts) >= 3:
                        try:
                            node_id = int(parts[0])
                            x = float(parts[1])
                            y = float(parts[2])
                            coordinates[node_id] = (x, y)
                        except (ValueError, IndexError):
                            continue
        
        return coordinates

    G = nx.Graph()
    coordinates = read_coordinates_from_file(input_file)
    G.add_nodes_from(coordinates.keys())
    pos = {node: (x, y) for node, (x, y) in coordinates.items()}

    # Các đường đi giả lập (output của chương trình solution theo thời gian thực)
    solution_paths = [
        [1, 2, 3, 4, 5],
        [1, 3, 2, 4, 5],
        [1, 3, 4, 2, 5],
        [1, 4, 3, 2, 5],
        [1, 4, 5, 2, 3]
    ]
    file = "F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/results/samplecode/125/pr107/pr107_01_unc_05_03.thop/pr107_01_unc_05_03.12589.thop.gay"
    def read_solution_paths(filename):
        solution_paths = []
        with open(filename, 'r') as f:
            for line in f:
                line = line.strip()
                if line:
                    try:
                        path = eval(line)  # Chuyển string thành list
                        solution_paths.append(path)
                    except Exception as e:
                        print(f"Lỗi khi xử lý dòng: {line} - {e}")
        return solution_paths
    solution_paths = read_solution_paths(file)

    fig, ax = plt.subplots(figsize=(10, 10))
    folder = outputfile 
    folder = folder.replace("results", "illustration")
    print(folder)
    if not os.path.isfile(folder):
        Path(folder).mkdir(parents=True, exist_ok=True)

    for filename in os.listdir(folder):
        file_path = os.path.join(folder, filename)
        try:
            if os.path.isfile(file_path):
                os.unlink(file_path)  # Xóa file
        except Exception as e:
            print(f"Không xóa được {file_path}: {e}")

    def create_imagine(frame):
        ax.clear()
        nx.draw(G, pos, node_size = 15, node_color='black', edge_color='gray', ax=ax)
        path = solution_paths[frame]
        edges = [(path[i], path[i+1]) for i in range(len(path)-1)]
        nx.draw_networkx_edges(G, pos, edgelist=edges, edge_color='red', width=1, ax=ax)
        plt.title(f"Frame {frame + 1}")
        plt.savefig(f"{folder}/frame{frame + 1}.png", bbox_inches='tight', dpi=300)


    #ani = FuncAnimation(fig, update, frames=len(solution_paths), interval=1000, repeat=False)
    for frame in range(len(solution_paths)):
        create_imagine(frame)

output_file = "F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/results/samplecode/125/pr107/pr107_01_unc_05_03.thop/pr107_01_unc_05_03.12589.thop"
inputfile = "F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/newTestCases/pr107-thop/pr107_01_unc_05_03.thop"
drawing(inputfile, output_file)