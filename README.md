# Курс «Параллельное программирование»

## Лабораторные работы

| № | Тема | Технология | Ссылка на отчет |
|---|------|------------|-----------------|
| 1 | Последовательное перемножение матриц | — | [Отчет](lab1/README.md) |
| 2 | Параллельное перемножение | OpenMP | [Отчет](lab2/README.md) |
| 3 | Параллельное перемножение | MPI | [Отчет](lab3/README.md) |
| 4 | Параллельное перемножение | CUDA | [Отчет](lab4/README.md) |

## Структура репозитория

```
.
├── lab1/  # Последовательная версия
│   ├── main.cpp
│   ├── generate.py
│   ├── verify.py
│   ├── graph.png
│   └── README.md
│
├── lab2/  # Параллельная версия (OpenMP)
│   ├── main.cpp
│   ├── generate.py
│   ├── verify.py
│   ├── plot.py
│   ├── graph_time.png
│   ├── graph_speedup.png
│   └── README.md
│
├── lab3/  # MPI
│   ├── main.cpp
│   ├── benchmark.py
│   ├── plot_graphs.py
│   ├── graph_time_mpi.png
│   ├── graph_speedup_mpi.png
│   ├── hpc_hostname.png
│   ├── hpc_results.png
│   ├── hpc_sacct.png
│   ├── README.md
│   └── .gitkeep
│
├── lab4/  # CUDA
│   ├── main.cu
│   ├── generate.py
│   ├── verify.py
│   ├── benchmark.py
│   ├── plot_graphs.py
│   ├── graph_time_cuda.png
│   ├── graph_speedup_cuda.png
│   ├── graph_overhead_cuda.png
│   ├── README.md
│   └── .gitkeep
│
├── .gitignore
└── README.md
```
