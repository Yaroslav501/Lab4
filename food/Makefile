# ========================================
# Проект: Поиск просроченных продуктов
# ========================================

# Компилятор
CXX = g++

# Флаги
CXXFLAGS_RELEASE = -std=c++17 -O2 -DNDEBUG -Wall -Wextra
CXXFLAGS_DEBUG   = -std=c++17 -g -O0 -Wall -Wextra -DDEBUG
CXXFLAGS = $(CXXFLAGS_RELEASE)  # по умолчанию — релиз

# Библиотеки
LDLIBS = -pthread

# Пути
SRCDIR = src
INCDIR = include
BUILDDIR = build
BINDIR = .

# Исходные файлы
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)
TARGET = $(BINDIR)/food_check

# Включаемые директории
INCLUDES = -I$(INCDIR)

# Цель по умолчанию
.PHONY: all debug release clean

all: release

# Релизная сборка
release: CXXFLAGS = $(CXXFLAGS_RELEASE)
release: $(TARGET)

# Отладочная сборка
debug: CXXFLAGS = $(CXXFLAGS_DEBUG)
debug: $(TARGET)

# Правило сборки объектных файлов
$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Правило линковки
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDLIBS) -o $@

# Создание директории build
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# Очистка
clean:
	rm -rf $(BUILDDIR) $(TARGET)

# Зависимости (автоматическая генерация — опционально)
# Для простоты пока не включаем, но можно добавить при желании
