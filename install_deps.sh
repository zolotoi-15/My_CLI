#!/bin/bash
# Скрипт установки зависимостей для Linux

echo "Установка зависимостей для CLI программы..."

# Определяем дистрибутив
if [ -f /etc/debian_version ]; then
    echo "Обнаружен Debian/Ubuntu"
    sudo apt-get update
    sudo apt-get install -y gcc make libreadline-dev
elif [ -f /etc/redhat-release ] || [ -f /etc/fedora-release ]; then
    echo "Обнаружен RHEL/CentOS/Fedora"
    sudo yum install -y gcc make readline-devel
elif [ -f /etc/arch-release ]; then
    echo "Обнаружен Arch Linux"
    sudo pacman -S --noconfirm gcc make readline
elif [ -f /etc/SuSE-release ]; then
    echo "Обнаружен openSUSE"
    sudo zypper install -y gcc make readline-devel
else
    echo "Не удалось определить дистрибутив. Установите вручную:"
    echo "- gcc"
    echo "- make"
    echo "- libreadline-dev или readline-devel"
fi

echo "Зависимости установлены!"
