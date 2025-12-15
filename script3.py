from concurrent.futures import ProcessPoolExecutor, wait, FIRST_COMPLETED
import subprocess

# Hàm chạy 1 lệnh trong shell
def run_command(cmd):
    try:
        result = subprocess.run(cmd, shell=True, capture_output=True, text=True)
        return f"[✓] Done: {cmd}\n{result.stdout}"
    except Exception as e:
        return f"[✗] Error: {cmd}\n{str(e)}"

if __name__ == "__main__":
    # Đọc danh sách lệnh từ file
    with open("instructionList.txt", "r") as f:
        commands = [line.strip() for line in f if line.strip()]

    max_workers = 2  # Số tiến trình chạy song song
    futures = set()
    i = 0

    with ProcessPoolExecutor(max_workers=max_workers) as executor:
        while i < len(commands) or futures:
            # Nếu còn slot trống và còn lệnh → đẩy tiếp
            while len(futures) < max_workers and i < len(commands):
                cmd = commands[i]
                futures.add(executor.submit(run_command, cmd))
                i += 1

            # Đợi 1 tiến trình hoàn thành để thay thế
            done, _ = wait(futures, return_when=FIRST_COMPLETED)
            for fut in done:
                # print(fut.result())  # In kết quả ra màn hình
                futures.remove(fut)
