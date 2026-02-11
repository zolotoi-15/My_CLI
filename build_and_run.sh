#!/bin/bash
# Скрипт сборки и запуска программы

echo "Сборка CLI программы..."

# Проверяем наличие необходимых инструментов
if ! command -v gcc &> /dev/null; then
    echo "Ошибка: gcc не установлен!"
    exit 1
fi

if ! command -v make &> /dev/null; then
    echo "Ошибка: make не установлен!"
    exit 1
fi

# Проверяем наличие библиотеки readline
if ! ldconfig -p | grep -q libreadline; then
    echo "Предупреждение: библиотека readline может быть не установлена"
    echo "Запустите ./install_deps.sh для установки зависимостей"
fi

# Собираем программу
make clean
make

if [ $? -eq 0 ]; then
    echo "Сборка успешно завершена!"
    echo "Запуск программы..."
    echo "================================"
    ./my_cli
else
    echo "Ошибка сборки!"
    exit 1
fi
