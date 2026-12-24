QT       += core gui widgets charts

# 配置头文件生成 MOC
CONFIG   += c++17

# 项目名
TARGET = RealDataGen
TEMPLATE = app

# 源文件
SOURCES += main.cpp \
    RealDataGen.cpp

# 头文件
HEADERS += \
    RealDataGen.h

# UI 文件
FORMS += \
    RealDataGen.ui\