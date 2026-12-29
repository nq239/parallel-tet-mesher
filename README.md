# Parallel Tet Mesher

![C++17](https://img.shields.io/badge/C%2B%2B-17-brightgreen) ![MPI](https://img.shields.io/badge/Parallel-MPI-blue) ![Linux](https://img.shields.io/badge/Platform-Linux-lightgrey)

Parallel Tet Mesher 将 STEP 实体转换为四面体网格，面向 Linux 工作站和集群。

## 项目功能

- **粗网格生成**。通过 OpenCascade 读取 STEP 模型，由定制 Netgen 生成初始四面体网格。
- 支持用 `-fmt geo` 和 `-fmt stl` 读取 CSG 几何及 STL 表面。

## 快速开始

### 构建

构建环境需要 CMake 3.13 或更高版本、支持 C++17 和 OpenMP 的编译器、MPI C++、METIS、GKlib 和 OpenCascade。请准备启用 OCC 的配套 Netgen 头文件 `nglib.h` 与动态库 `libnglib.so`。请使用提供 `Ng_CSG_GenerateVolumeMesh` 等扩展接口的定制版。仓库不包含这些依赖或 STEP 模型。

若 `nglib.h` 使用 `OCCGEOMETRY` 宏控制 STEP 接口声明，请将 `-DOCCGEOMETRY` 加入 C++ 编译选项。以下示例假定依赖安装在同一前缀下，OpenCascade 使用 7.5.0。在源码根目录执行，将依赖路径替换为实际安装位置。

```bash
export MESH_PREFIX=/path/to/mesh-dependencies
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DMESH_NETGEN_ROOT="$MESH_PREFIX"
cmake --build build --parallel
```

<details>
<summary>依赖分开安装时的配置</summary>

| CMake 参数 | 用途 |
| --- | --- |
| `MESH_NETGEN_INCLUDE_DIR` | `nglib.h` 所在目录 |
| `MESH_NETGEN_LIBRARY_DIR` | Netgen 库所在目录 |
| `MESH_OCC_INCLUDE_DIR` | OpenCascade 头文件目录 |
| `MESH_GKLIB_LIBRARY` | `libGKlib.a` 的完整路径 |
| `MESH_OCC_LIBRARIES` | OpenCascade 库的完整路径列表，用分号分隔 |

如果 METIS 安装在单独的位置，可将其库目录加入编译器搜索路径，例如 GCC 的 `LIBRARY_PATH`。运行时如果找不到动态库，将对应的库目录加入 `LD_LIBRARY_PATH`。

</details>

### 运行 STEP 算例

以边长 10 的立方体为例，设定最大网格尺寸为 2。请将示例路径替换为闭合实体的 STEP 文件，并按实际模型尺寸调整参数。

```bash
mkdir -p results/demo
OMP_NUM_THREADS=1 mpirun -np 1 ./build/parallel_tet_mesher \
  -i /path/to/model.step -fmt step -o results/demo/ \
  --maxh 2 --minh 0 --grading 0.225
```

请显式传入 `--grading`，并保留 `-o` 目录末尾的 `/`。尺寸选项使用双短横线 `--maxh` 和 `--minh`。输入格式以本页的功能列表为准，`--help` 中保留了其他格式的提示。

### 查看输出

| 路径（相对于 `-o`） | 内容 |
| --- | --- |
| `test_occ/test_occ.vol` | Netgen 格式的粗网格 |

检查日志中的 `Number of volume elements` 大于零，并确认粗网格文件非空。

## 开源协议

本项目基于 [Apache License 2.0](LICENSE) 开源。
