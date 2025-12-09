#!/bin/bash

# ═══════════════════════════════════════════════════════════════════════════
#                    🚀 LAUNCHER ДЛЯ ЛАБОРАТОРНЫХ РАБОТ
# ═══════════════════════════════════════════════════════════════════════════

# Цвета для красивого вывода
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
PURPLE='\033[0;35m'
CYAN='\033[0;36m'
WHITE='\033[1;37m'
NC='\033[0m' # No Color
BOLD='\033[1m'

# Директория со скриптом
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Функция для печати заголовка
print_header() {
    clear
    echo -e "${CYAN}"
    echo "╔═══════════════════════════════════════════════════════════════╗"
    echo "║                                                               ║"
    echo "║              ЛАУНЧЕР ЛАБОРАТОРНЫХ РАБОТ                       ║"
    echo "║             Алгоритмы и структуры данных                      ║"
    echo "║                                                               ║"
    echo "╚═══════════════════════════════════════════════════════════════╝"
    echo -e "${NC}"
}

# Функция для печати меню
print_menu() {
    echo -e "${BOLD}${WHITE}  Выберите лабораторную работу:${NC}"
    echo ""
    echo -e "    ${GREEN}[1]${NC}  📁 Лабораторная работа №1  ${PURPLE}(1laba/1laba)${NC}"
    echo -e "    ${GREEN}[2]${NC}  📁 Лабораторная работа №2  ${PURPLE}(2laba/programm)${NC}"
    echo -e "    ${GREEN}[3]${NC}  📁 Лабораторная работа №3  ${PURPLE}(laba3/main)${NC}"
    echo -e "    ${GREEN}[4]${NC}  📁 Лабораторная работа №4  ${PURPLE}(laba4/main)${NC}"
    echo -e "    ${GREEN}[5]${NC}  📁 Лабораторная работа №5  ${PURPLE}(laba5/main)${NC}"
    echo ""
    echo -e "    ${RED}[q]${NC}  🚪 Выход"
    echo ""
    echo -e "${CYAN}══════════════════════════════════════════════════════════════════${NC}"
    echo ""
}

# Функция для запуска программы
run_program() {
    local program_path="$1"
    local lab_name="$2"
    local program_dir="$(dirname "$program_path")"
    
    if [[ -x "$program_path" ]]; then
        echo ""
        echo -e "${GREEN}▶ Запуск ${lab_name}...${NC}"
        echo -e "${CYAN}────────────────────────────────────────────────────────────────${NC}"
        echo ""
        
        # Переходим в директорию программы для корректной работы с файлами
        cd "$program_dir"
        "$program_path"
        local exit_code=$?
        cd "$SCRIPT_DIR"
        
        echo ""
        echo -e "${CYAN}────────────────────────────────────────────────────────────────${NC}"
        if [[ $exit_code -eq 0 ]]; then
            echo -e "${GREEN}✓ Программа завершилась успешно (код: $exit_code)${NC}"
        else
            echo -e "${YELLOW}⚠ Программа завершилась с кодом: $exit_code${NC}"
        fi
    else
        echo ""
        echo -e "${RED}✗ Ошибка: Файл '$program_path' не найден или не является исполняемым!${NC}"
        echo -e "${YELLOW}  Попробуйте скомпилировать программу:${NC}"
        echo -e "${WHITE}  cd $program_dir && gcc -o $(basename "$program_path") *.c${NC}"
    fi
    
    echo ""
    echo -e "${WHITE}Нажмите Enter для продолжения...${NC}"
    read -r
}

# Компиляция программы
compile_program() {
    local source_dir="$1"
    local output_name="$2"
    
    echo -e "${YELLOW}⚙ Компиляция программы...${NC}"
    cd "$source_dir"
    gcc -o "$output_name" *.c 2>&1
    local result=$?
    cd "$SCRIPT_DIR"
    
    if [[ $result -eq 0 ]]; then
        echo -e "${GREEN}✓ Компиляция успешна!${NC}"
        return 0
    else
        echo -e "${RED}✗ Ошибка компиляции!${NC}"
        return 1
    fi
}

# Главный цикл
main() {
    while true; do
        print_header
        print_menu
        
        echo -ne "${BOLD}${WHITE}  Ваш выбор [1-5, q]: ${NC}"
        read -r choice
        
        case $choice in
            1)
                run_program "$SCRIPT_DIR/1laba/1laba" "Лабораторная работа №1"
                ;;
            2)
                run_program "$SCRIPT_DIR/2laba/programm" "Лабораторная работа №2"
                ;;
            3)
                run_program "$SCRIPT_DIR/laba3/main" "Лабораторная работа №3"
                ;;
            4)
                run_program "$SCRIPT_DIR/laba4/main" "Лабораторная работа №4"
                ;;
            5)
                run_program "$SCRIPT_DIR/laba5/main" "Лабораторная работа №5"
                ;;
            q|Q|quit|exit)
                echo ""
                echo -e "${GREEN}👋 До свидания!${NC}"
                echo ""
                exit 0
                ;;
            c|C)
                echo ""
                echo -e "${YELLOW}Выберите номер лабы для компиляции (1-5):${NC}"
                read -r comp_choice
                case $comp_choice in
                    1) compile_program "$SCRIPT_DIR/1laba" "1laba" ;;
                    2) compile_program "$SCRIPT_DIR/2laba" "programm" ;;
                    3) compile_program "$SCRIPT_DIR/laba3" "main" ;;
                    4) compile_program "$SCRIPT_DIR/laba4" "main" ;;
                    5) compile_program "$SCRIPT_DIR/laba5" "main" ;;
                    *) echo -e "${RED}Неверный выбор!${NC}" ;;
                esac
                echo -e "${WHITE}Нажмите Enter для продолжения...${NC}"
                read -r
                ;;
            *)
                echo ""
                echo -e "${RED}✗ Неверный выбор! Введите число от 1 до 5 или 'q' для выхода.${NC}"
                sleep 1
                ;;
        esac
    done
}

# Проверка аргументов командной строки для быстрого запуска
if [[ $# -gt 0 ]]; then
    case $1 in
        1) run_program "$SCRIPT_DIR/1laba/1laba" "Лабораторная работа №1" ;;
        2) run_program "$SCRIPT_DIR/2laba/programm" "Лабораторная работа №2" ;;
        3) run_program "$SCRIPT_DIR/laba3/main" "Лабораторная работа №3" ;;
        4) run_program "$SCRIPT_DIR/laba4/main" "Лабораторная работа №4" ;;
        5) run_program "$SCRIPT_DIR/laba5/main" "Лабораторная работа №5" ;;
        -h|--help)
            echo "Использование: $0 [номер_лабы]"
            echo ""
            echo "Без аргументов - интерактивное меню"
            echo "С аргументом (1-5) - запуск указанной лабы"
            echo ""
            echo "Примеры:"
            echo "  $0       # Открыть меню"
            echo "  $0 1     # Запустить лабу №1"
            echo "  $0 3     # Запустить лабу №3"
            ;;
        *)
            echo -e "${RED}Неверный аргумент: $1${NC}"
            echo "Используйте: $0 [1-5] или $0 --help"
            exit 1
            ;;
    esac
else
    main
fi

