@echo off

set PROJECT_DIR=%~dp0..
set CXX=clang-cl

cmake -S "%PROJECT_DIR%" -B "%PROJECT_DIR%/build/clang" -T "ClangCL"
