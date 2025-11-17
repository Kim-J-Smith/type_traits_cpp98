import os
import subprocess
import glob
import shutil
import matplotlib.pyplot as plt

# CMake -G 
cmake__g = '' # can be 'Visual Studio 17 2022', 'Unix Makefiles', 'MinGW Makefiles', 'Ninja'

# CMake -DCMAKE_CXX_COMPILER
cmake__dcmake_cxx_compiler = '' # 'g++', 'clang++', 'cl'

# file path
current_file_path = os.path.abspath(__file__)
current_dir_path = os.path.dirname(current_file_path)
target_dir = os.path.join(current_dir_path, 'test_all_results')

# test paths
sub_test_list = [
    "test_is_convertible", 
    "test_is_default_constructible",
    "test_primary_type_categories",
    "test_is_composite_type_categories",
]

def get_all_of_the_test_results():
    # creat a dir to store the results
    if not os.path.isdir(target_dir):
        os.mkdir(target_dir)

    for index, path in enumerate(sub_test_list):
        source_dir = os.path.join(current_dir_path, path, 'build')

        print(f"[{index+1}/{len(sub_test_list)}]")

        cmake_cmd_list = []
        if cmake__g != '':
            cmake_cmd_list = ["cmake", "-B", "build", "-G", cmake__g]
        else:
            cmake_cmd_list = ["cmake", "-B", "build"]

        if cmake__dcmake_cxx_compiler != '':
            cmake_cmd_list.append('-DCMAKE_CXX_COMPILER=' + cmake__dcmake_cxx_compiler)

        build_result = subprocess.run(
            cmake_cmd_list,
            cwd=os.path.join(current_dir_path, path),
            capture_output=True,
            text=True,
            encoding='utf-8',
        )

        if build_result.returncode != 0:
            print(f"!!! Something wrong when use 'cmake -B build' in {os.path.join(current_dir_path, path)}")
            print(f'cmake : {build_result.stderr}\n{build_result.stdout}')
            if os.path.isdir(source_dir):
                shutil.rmtree(source_dir)
            exit(1)
        else:
            print("> The task of generating and compiling the script has been completed")

        build_result = subprocess.run(
            "cmake --build build --target run",
            cwd=os.path.join(current_dir_path, path),
            capture_output=True,
            text=True,
            encoding='utf-8',
            shell=True
        )

        if build_result.returncode != 0:
            print(f"Something wrong when use 'cmake --build build --target run' in {os.path.join(current_dir_path, path)}")
            print(f'cmake : {build_result.stderr}\n{build_result.stdout}')
            if os.path.isdir(source_dir):
                shutil.rmtree(source_dir)
            exit(1)
        else:
            print("> The build task has been completed")

        ## Finish build and try to move

        source_files = glob.glob(os.path.join(source_dir, "*_results.txt"))

        for file_path in source_files:
            if os.path.isfile(file_path):
                file_name = os.path.basename(file_path)
                target_path = os.path.join(target_dir, file_name)
                # When moving a file (cutting), the source file will be deleted
                shutil.move(file_path, target_path)

        shutil.rmtree(source_dir)
        print(f"-- Finish build and test {path}")


def get_error_number(output_file, prefix):
    with open(output_file, 'r') as f:
        for line in f:
            if line.startswith(prefix):
                return int(line.split(':')[1].strip())
    return -1

def analyze_results_and_generate_graph():
    analyze_files = glob.glob(os.path.join(target_dir, '*_results.txt'))
    if not analyze_files:
        print("Warning: No test result files were found and analysis is not possible")
        return

    # Store all result data: [(Test name, cpp98 error count, cpp11 error count),...]
    results_data = []

    for file in analyze_files:
        file_name = os.path.basename(file)
        test_name = file_name.replace('_results.txt', '')

        cpp98_err = get_error_number(file, "test_cpp98_error_number:")
        cpp11_err = get_error_number(file, "test_cpp11_error_number:")
        
        results_data.append((test_name, cpp98_err, cpp11_err))
        print(f"> extract {test_name} result: cpp98={cpp98_err}, cpp11={cpp11_err}")

    table_path = os.path.join(target_dir, "results_summary_table.txt")
    with open(table_path, 'w', encoding='utf-8') as f:
        # table caption
        f.write(f"{'test name':<30} | {'C++98 error count':<12} | {'C++11 error count':<12}\n")
        f.write("-" * 60 + "\n")
        # write data
        for test_name, cpp98, cpp11 in results_data:
            f.write(f"{test_name:<30} | {cpp98:<12} | {cpp11:<12}\n")
    print(f"> The table has been saved to: {table_path}")

    try:
        # Extract drawing data
        test_names = [item[0] for item in results_data]
        cpp98_errors = [item[1] for item in results_data]
        cpp11_errors = [item[2] for item in results_data]

        x = range(len(test_names))
        width = 0.35  # Column width
        plt.figure(figsize=(10, 6))

        plt.bar([i - width/2 for i in x], cpp98_errors, width, label='C++98', color='skyblue')
        plt.bar([i + width/2 for i in x], cpp11_errors, width, label='C++11', color='orange')

        plt.xlabel('test case')
        plt.ylabel('Error in quantitate')
        plt.title('A comparison of the number of errors between C++98 and C++11 standards')
        plt.xticks(x, test_names, rotation=30)  # Rotate the labels to avoid overlapping
        plt.legend()
        plt.tight_layout()  # Automatically adjust the layout

        graph_path = os.path.join(target_dir, "error_comparison.png")
        plt.savefig(graph_path, dpi=300)
        print(f"> The comparison image has been saved to: {graph_path}")
        plt.close()

    except Exception as e:
        print(f"Error occurred when generating the chart: {str(e)}")

if __name__ == "__main__":

    get_all_of_the_test_results()

    print("\033[32mSUCCESS GET RESULTS, START ANALYZING ...\033[0m")

    analyze_results_and_generate_graph()

