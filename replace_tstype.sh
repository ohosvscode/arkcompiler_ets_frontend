#!/bin/bash

# 批量替换TsType()调用为TsTypeChecker()
# 只替换与nullptr比较的情况

echo "开始批量替换TsType()调用..."

# 替换 TsType() == nullptr
find /home/polyhedron/arkcompiler/ets_frontend -name "*.cpp" -exec sed -i 's/\([[:alnum:]_]*\)->TsType() == nullptr/\1->TsTypeChecker() == nullptr/g' {} \;
find /home/polyhedron/arkcompiler/ets_frontend -name "*.cpp" -exec sed -i 's/\([[:alnum:]_]*\)\.TsType() == nullptr/\1.TsTypeChecker() == nullptr/g' {} \;

# 替换 TsType() != nullptr
find /home/polyhedron/arkcompiler/ets_frontend -name "*.cpp" -exec sed -i 's/\([[:alnum:]_]*\)->TsType() != nullptr/\1->TsTypeChecker() != nullptr/g' {} \;
find /home/polyhedron/arkcompiler/ets_frontend -name "*.cpp" -exec sed -i 's/\([[:alnum:]_]*\)\.TsType() != nullptr/\1.TsTypeChecker() != nullptr/g' {} \;

echo "批量替换完成！"
