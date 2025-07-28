import argparse
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor

def run_test(test_path, es2panda_path):
    """
    Запускает es2panda для указанного теста и сохраняет результат.

    Args:
        test_path (str): Полный путь к файлу теста.
        es2panda_path (str): Путь к исполняемому файлу es2panda.
    """
    output_path = os.path.splitext(test_path)[0] + "-expected.txt"
    command = [es2panda_path, "--dump-ast", test_path]

    # print(' '.join(command) + " > " + output_path)
    try:
        result = subprocess.run(
            command,
            capture_output=True,
            text=True,
            check=True
        )
        with open(output_path, "w", encoding="utf-8") as f:
            f.write(result.stdout)
        print(f"Тест успешно выполнен для: {test_path}")
    except FileNotFoundError:
        print(f"Ошибка: Не найден исполняемый файл: {es2panda_path}")
    except subprocess.CalledProcessError as e:
        with open(output_path, "w", encoding="utf-8") as f:
            f.write(e.stdout)
        # print(f"Ошибка при выполнении теста {test_path}: {e}")
        # print(f"Stderr: {e.stderr}\n\nStdout: e.stdout\n\n")

def main():
    """
    Основная функция для обработки аргументов и запуска тестов.
    """
    parser = argparse.ArgumentParser(description="Параллельный запуск тестов es2panda.")
    parser.add_argument("testlist", help="Путь к файлу со списком тестов.")
    parser.add_argument("es2panda", help="Путь к исполняемому файлу es2panda.")
    parser.add_argument("frontend_root", help="Путь к корневой папке проекта frontend.")
    args = parser.parse_args()

    # Проверка существования файлов и папок
    if not os.path.isfile(args.testlist):
        print(f"Ошибка: Файл со списком тестов не найден: {args.testlist}")
        return
    if not os.path.isfile(args.es2panda):
        print(f"Ошибка: Исполняемый файл es2panda не найден: {args.es2panda}")
        return
    if not os.path.isdir(args.frontend_root):
        print(f"Ошибка: Корневая папка проекта frontend не найдена: {args.frontend_root}")
        return

    # Чтение и фильтрация списка тестов
    try:
        with open(args.testlist, "r", encoding="utf-8") as f:
            tests = [line.strip() for line in f if line.strip() and not line.strip().startswith("#")]
    except IOError as e:
        print(f"Ошибка при чтении файла со списком тестов: {e}")
        return

    # Добавление корневого пути к каждому тесту
    full_test_paths = [os.path.join(f"{args.frontend_root}/ets2panda/test", test) for test in tests]

    # Параллельный запуск тестов
    with ThreadPoolExecutor() as executor:
        executor.map(lambda test_path: run_test(test_path, args.es2panda), full_test_paths)

if __name__ == "__main__":
    main()
    
# python3 -B /home/alex/panda_my_fork/arkcompiler/ets_frontend/parser.py /home/alex/panda_my_fork/arkcompiler/ets_frontend/failed.txt /home/alex/panda_my_fork/arkcompiler/release_build/bin/es2panda /home/alex/panda_my_fork/arkcompiler/ets_frontend