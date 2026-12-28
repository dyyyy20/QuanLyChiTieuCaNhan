cmake_minimum_required(VERSION 3.16)
project(QuanLyChiTieu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(DANH_SACH_NGUON
    SRC/Chinh.cpp

    # Phan loi C++ thuan (5 thanh vien tu viet)
    SRC/QuanLy/DuLieuChung.h
    SRC/QuanLy/XuLyTongQuan.h
    SRC/QuanLy/XuLyTongQuan.cpp
    SRC/QuanLy/XuLyThongKeChiTieu.h
    SRC/QuanLy/XuLyThongKeChiTieu.cpp
    SRC/QuanLy/XuLyLichSuChiTieu.h
    SRC/QuanLy/XuLyLichSuChiTieu.cpp
    SRC/QuanLy/XuLySoSanhThang.h
    SRC/QuanLy/XuLySoSanhThang.cpp
    SRC/QuanLy/XuLyCaNhanCaiDat.h
    SRC/QuanLy/XuLyCaNhanCaiDat.cpp

    # Phan giao dien Qt 6 Widgets (AI ho tro dung)
    SRC/GiaoDien/TienIchHienThi.h
    SRC/GiaoDien/BieuDoVeTay.h
    SRC/GiaoDien/BieuDoVeTay.cpp
    SRC/GiaoDien/KhungTongQuan.h
    SRC/GiaoDien/KhungTongQuan.cpp
    SRC/GiaoDien/KhungThongKeChiTieu.h
    SRC/GiaoDien/KhungThongKeChiTieu.cpp
    SRC/GiaoDien/KhungLichSuChiTieu.h
    SRC/GiaoDien/KhungLichSuChiTieu.cpp
    SRC/GiaoDien/KhungSoSanhThang.h
    SRC/GiaoDien/KhungSoSanhThang.cpp
    SRC/GiaoDien/KhungCaNhanCaiDat.h
    SRC/GiaoDien/KhungCaNhanCaiDat.cpp
    SRC/GiaoDien/CuaSoChinh.h
    SRC/GiaoDien/CuaSoChinh.cpp
)

add_executable(QuanLyChiTieu WIN32 ${DANH_SACH_NGUON})

target_include_directories(QuanLyChiTieu PRIVATE
    "${CMAKE_SOURCE_DIR}/SRC/QuanLy"
    "${CMAKE_SOURCE_DIR}/SRC/GiaoDien"
)

target_compile_options(QuanLyChiTieu PRIVATE
    -Wall
    -Wextra
    -finput-charset=UTF-8
    -fexec-charset=UTF-8
)

target_link_libraries(QuanLyChiTieu PRIVATE Qt6::Widgets)

set_target_properties(QuanLyChiTieu PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/Main"
)
