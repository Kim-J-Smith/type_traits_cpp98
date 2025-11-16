import os
import subprocess
import glob
import shutil

# file path
current_file_path = os.path.abspath(__file__)
current_dir_path = os.path.dirname(current_file_path)

# test paths
sub_test_list = ["test_is_convertible", "test_is_default_constructible"]

if __name__ == "__main__":
    # creat a dir to store the results
    target_dir = os.path.join(current_dir_path, 'test_all_results')
    if not os.path.isdir(target_dir):
        os.mkdir(target_dir)

    for path in sub_test_list:
        build_result = subprocess.run(
            "cmake -B build",
            cwd=os.path.join(current_dir_path, path),
            capture_output=True,
            text=True,
            check=True
        )

        if build_result.returncode != 0:
            print(f"Something wrong when use 'cmake -B build' in {os.path.join(current_dir_path, path)}")
            break

        build_result = subprocess.run(
            "cmake --build build --target run",
            cwd=os.path.join(current_dir_path, path),
            capture_output=True,
            text=True,
            check=True
        )

        if build_result.returncode != 0:
            print(f"Something wrong when use 'cmake --build build --target run' in {os.path.join(current_dir_path, path)}")
            break

        ## Finish build and try to move
        source_dir = os.path.join(current_dir_path, path, 'build')

        source_files = glob.glob(os.path.join(source_dir, "*_results.txt"))

        for file_path in source_files:
            if os.path.isfile(file_path):
                file_name = os.path.basename(file_path)
                target_path = os.path.join(target_dir, file_name)
                # 移动文件（剪切），源文件会被删除
                shutil.move(file_path, target_path)

        shutil.rmtree(source_dir)
        print(f"Finish build and test {path}")

