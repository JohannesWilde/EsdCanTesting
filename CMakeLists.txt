cmake_minimum_required(VERSION 3.16)

project(EsdBitShifting LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(third_party)

add_executable(EsdBitShifting
    main.cpp
)

target_link_libraries(EsdBitShifting
    PRIVATE gtest_main
)

include(GNUInstallDirs)
install(TARGETS EsdBitShifting
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
