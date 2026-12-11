# Курс «Параллельное программирование»

## Лабораторные работы

| № | Тема | Технология | Ссылка на отчет |
|---|------|------------|-----------------|
| 1 | Последовательное перемножение матриц | — | [Отчет](lab1/README.md) |
| 2 | Параллельное перемножение | OpenMP | [Отчет](lab2/README.md) |
| 3 | Параллельное перемножение | MPI | [Отчет](lab3/README.md) |
| 4 | Параллельное перемножение | CUDA | [Отчет](lab4/README.md) |

## Структура репозитория

```.
├── lab1/ # Последовательная версия
│ ├── main.cpp
│ ├ ── generate.py
│ ├── verify.py
│ ├── график.png
│ └── README.md
│
├── lab2/ # Параллельная версия (OpenMP)
│ ├── main.cpp
│ ├── generate.py
│ ├── verify.py
│ ├── plot.py
│ ├── graph_time.формат PNG
│ ├── graph_speedup.формат PNG
│ └── README-файле.МД
│
├── lab3/ # ИМБ
│ ├── main.cpp # программа умножения (MPI_Wtime + barrier)
│ ├── benchmark.py # замеры времени на разных размерах/процессах
│ ├── plot_graphs.py # построение графиков
│ ├── graph_time_mpi.png # график времени
│ ├── graph_speedup_mpi.png # график ускорения
│ ├── hpc_hostname.png # скриншот узла (n246)
│ ├── hpc_results.png # скриншот результатов запуска
│ ├── hpc_sacct.png # скриншот sacct (учёт Slurm)
│ ├── README.md # отчёт по лабе
│ └── .gitkeep
│
├── lab4/ # CUDA (в разработке)
│
├── .gitignore
└── README.md
