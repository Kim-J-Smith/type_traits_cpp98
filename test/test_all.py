import os
import subprocess
import glob
import shutil

# CMake -G 
cmake__g = '' # can be 'Visual Studio 17 2022', 'Unix Makefiles', 'MinGW Makefiles', 'Ninja'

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

    for index, path in enumerate(sub_test_list):

        print(f"[{index+1}/{len(sub_test_list)}]")

        cmake_cmd_list = []
        if cmake__g != '':
            cmake_cmd_list = ["cmake", "-B", "build", "-G", cmake__g]
        else:
            cmake_cmd_list = ["cmake", "-B", "build"]
        build_result = subprocess.run(
            cmake_cmd_list,
            cwd=os.path.join(current_dir_path, path),
            capture_output=True,
            text=True,
            encoding='utf-8',
            check=True
        )

        if build_result.returncode != 0:
            print(f"Something wrong when use 'cmake -B build' in {os.path.join(current_dir_path, path)}")
            print(f'cmake : {build_result.stderr}')
            break
        else:
            print("> The task of generating and compiling the script has been completed")

        build_result = subprocess.run(
            "cmake --build build --target run",
            cwd=os.path.join(current_dir_path, path),
            capture_output=True,
            text=True,
            encoding='utf-8',
            check=True,
            shell=True
        )

        if build_result.returncode != 0:
            print(f"Something wrong when use 'cmake --build build --target run' in {os.path.join(current_dir_path, path)}")
            print(f'cmake : {build_result.stderr}')
            break
        else:
            print("> The build task has been completed")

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
        print(f"-- Finish build and test {path}")

