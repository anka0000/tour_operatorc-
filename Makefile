# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

# Целевой файл
TARGET = tour_operator

# Исходные файлы (лежат в папке src)
SOURCES = src/main.cpp src/tour.cpp

# Объектные файлы (будут созданы в папке obj)
OBJECTS = obj/main.o obj/tour.o

# Папки
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = .
INCLUDE_DIR = include

# Основная цель
all: $(TARGET)

# Создание исполняемого файла из объектных файлов
$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CXX) $(OBJECTS) -o $(TARGET)

# Компиляция main.cpp в объектный файл
obj/main.o: src/main.cpp include/tour.h
	mkdir -p obj
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o obj/main.o

# Компиляция tour.cpp в объектный файл
obj/tour.o: src/tour.cpp include/tour.h
	mkdir -p obj
	$(CXX) $(CXXFLAGS) -c src/tour.cpp -o obj/tour.o

# Очистка объектных файлов и исполняемого файла
clean:
	rm -rf obj
	rm -f $(TARGET)

# Полная очистка (включая файл с данными)
cleanall: clean
	rm -f tours.txt

# Запуск программы
run: $(TARGET)
	./$(TARGET)

# Запуск с указанием файла базы данных
run-db: $(TARGET)
	./$(TARGET) my_tours.txt

# Отладка (сборка с отладочной информацией)
debug: CXXFLAGS += -g
debug: clean all

# Сборка с оптимизацией
release: CXXFLAGS += -O2
release: clean all

# Показать справку
help:
	@echo "Доступные команды:"
	@echo "  make          - собрать программу"
	@echo "  make run      - собрать и запустить"
	@echo "  make clean    - удалить объектные файлы"
	@echo "  make cleanall - удалить всё (включая tours.txt)"
	@echo "  make debug    - собрать с отладкой (gdb)"
	@echo "  make release  - собрать с оптимизацией"
	@echo "  make help     - показать эту справку"

# Объявляем цели, которые не являются файлами
.PHONY: all clean cleanall run run-db debug release help
