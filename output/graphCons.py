import matplotlib.pyplot as plt
import numpy as np
import argparse
import os

parser = argparse.ArgumentParser()
parser.add_argument('--title', type=str, help='Title of the graph')
parser.add_argument('--inp', type=str, help='File input 1') # du lieu tu map 1
args = parser.parse_args()

# Dữ liệu của thuật toán 1
time_points = [25, 50, 75, 100, 125]  # Thời gian (%)
mean_results_1 = [80, 82, 85, 87, 88]
std_dev_1 = [2, 1.5, 1.8, 1.2, 1.0]

# Dữ liệu của thuật toán 2
mean_results_2 = [78, 81, 83, 86, 87]
std_dev_2 = [2.5, 2.0, 1.7, 1.4, 1.1]

with open(args.inp, "r") as f:
    mean_results_1 = [float(x.strip()) for x in f.readline().strip().split(",") if x.strip()]
    std_dev_1 = [float(x.strip()) for x in f.readline().strip().split(",") if x.strip()]
    mean_results_2 = [float(x.strip()) for x in f.readline().strip().split(",") if x.strip()]
    std_dev_2 = [float(x.strip()) for x in f.readline().strip().split(",") if x.strip()]

# Thiết lập font và style
plt.rcParams.update({
    'font.size': 14,
    'font.family': 'serif',
    'axes.labelsize': 16,
    'axes.titlesize': 18,
    'legend.fontsize': 12,
    'xtick.labelsize': 12,
    'ytick.labelsize': 12
})

# Chuyển về numpy array
time_points = np.array(time_points)
mean_results_1 = np.array(mean_results_1)
std_dev_1 = np.array(std_dev_1)
mean_results_2 = np.array(mean_results_2)
std_dev_2 = np.array(std_dev_2)

# Vẽ biểu đồ
plt.figure(figsize=(8, 6))

# Thuật toán 1
plt.plot(time_points, mean_results_1, marker='o', color='navy', label='sample', linewidth=2)
plt.fill_between(time_points, mean_results_1 - std_dev_1, mean_results_1 + std_dev_1,
                 color='skyblue', alpha=0.3)

# Thuật toán 2
plt.plot(time_points, mean_results_2, marker='s', color='darkorange', label='optimize', linewidth=2)
plt.fill_between(time_points, mean_results_2 - std_dev_2, mean_results_2 + std_dev_2,
                 color='navajowhite', alpha=0.4)

plt.xlabel('Time (%)')
plt.ylabel('Objective Value')
plt.title(args.title)
plt.grid(True, linestyle='--', alpha=0.6)
plt.legend()
plt.tight_layout()

output_path = f"F:/TranLeAnhPha/Storage/Areas/PhD/ThOP/pictures/{args.title}.png"
os.makedirs(os.path.dirname(output_path), exist_ok=True)
plt.savefig(output_path, dpi=300)
# plt.show()
