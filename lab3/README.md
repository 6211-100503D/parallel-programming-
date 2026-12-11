# Лабораторная работа 3: Параллельное перемножение матриц (MPI)

## Описание
Реализация умножения квадратных матриц с использованием MPI.
Матрица A разбивается по строкам и распределяется между процессами
через MPI_Scatter. Матрица B транслируется всем процессам через MPI_Bcast.
Результат собирается на процесс 0 через MPI_Gather.

## Особенности
- Замер времени через MPI_Wtime с MPI_Barrier (корректный замер всей системы).
- Накопление в long long для защиты от переполнения.
- Требует, чтобы размер N делился на число процессов.

## Сборка
mpicxx -O3 main.cpp -o lab3_mpi

## Запуск
mpiexec -n <кол-во_процессов> ./lab3_mpi A.txt B.txt result.txt

## Формат файлов
Первая строка — размер N, далее N строк по N чисел.

## Результаты (N=512)
| Процессы | Время (сек) | Ускорение |
|----------|-------------|-----------|
| 1        | 0.288956    | 1.00      |
| 2        | 0.226751    | 1.27      |
| 4        | 0.122056    | 2.37      |
| 8        | 0.062729    | 4.61      |

## Среда
Ubuntu 24.04 (WSL2), MPICH 4.3.2, GCC.

## Графики

### Время выполнения
![Time](graph_time_mpi.png)

### Ускорение
![Speedup](graph_speedup_mpi.png)

## Запуск на суперкомпьютере СГАУ

Задание запускалось через планировщик SLURM на кластере `sk.ssau.ru` (узел n246). Общее время выполнения: 2 минуты 6 секунд.

### SLURM-скрипт (run_bench.sh)

```bash
#!/bin/bash
#SBATCH --job-name=lab3_bench
#SBATCH --time=01:00:00
#SBATCH --nodes=1
#SBATCH --ntasks=8
#SBATCH --output=bench_result.txt

module load intel/mpi4

SIZES="200 400 800 1200 1600 2000"
PROCS="1 2 4 8"

for N in $SIZES; do
    python3 gen.py $N
    for P in $PROCS; do
        if [ $P -le $SLURM_NTASKS ]; then
            echo "=== N=$N, procs=$P ==="
            mpirun -n $P ./lab3_mpi A.txt B.txt result.txt 2>&1 | grep RESULT_CSV
        fi
    done
done
