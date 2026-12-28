# Лабораторная работа №2. OpenMP

## Задание
Модифицировать программу из Л/р №1 для параллельной работы по технологии OpenMP.
Провести серию экспериментов с разным количеством потоков (1, 2, 4, 8) и разными размерами матриц (200, 400, 800, 1200, 1600, 2000).

## Структура

```
lab2/
├── src/
│   └── matmul_omp.cpp      # исходный код с OpenMP
├── scripts/
│   ├── gen.py              # генератор матриц
│   └── verify.py           # верификация через NumPy
├── data/                   # A_N.txt, B_N.txt
├── results/                # C_N_tT.txt, omp_times.csv
└── README.md
```

## Требования
- Компилятор C++17 с поддержкой OpenMP (`g++` из MSYS2 UCRT64)
- Python 3 + NumPy
- PowerShell (Windows) или bash (Linux)

## Сборка

```powershell
g++ -O2 -std=c++17 -fopenmp src\matmul_omp.cpp -o src\matmul_omp.exe
```

## Генерация данных

```powershell
py scripts\gen.py 200 400 800 1200 1600 2000
```

Формат файла: первая строка — размер `N`, далее `N` строк по `N` чисел.

## Запуск

```powershell
.\src\matmul_omp.exe data\A_200.txt data\B_200.txt results\C_200_t4.txt 4
```

Аргументы: `A.txt B.txt C.txt threads`.

## Серия экспериментов

```powershell
$sizes = 200, 400, 800, 1200, 1600, 2000
$threads = 1, 2, 4, 8

"N,threads,time_s,ops,GFLOPS" | Out-File results\omp_times.csv -Encoding utf8

foreach ($n in $sizes) {
    foreach ($t in $threads) {
        $out = & .\src\matmul_omp.exe "data\A_$n.txt" "data\B_$n.txt" "results\C_${n}_t$t.txt" $t
        Write-Host $out
        $out | Add-Content results\omp_times.csv
    }
}
```

## Верификация

```powershell
foreach ($n in $sizes) {
    Copy-Item "results\C_${n}_t1.txt" "results\C_$n.txt" -Force
}
py scripts\verify.py 200 400 800 1200 1600 2000
```

Ожидаемый вывод: `N=...: OK` для каждого размера.

## Реализация
- `#pragma omp parallel for schedule(static)` по внешнему циклу `i`.
- Число потоков задаётся аргументом командной строки и через `omp_set_num_threads`.
- Замер времени — `omp_get_wtime()`.
- Порядок циклов `i-k-j` (кэш-дружественный).
- Компиляция с флагом `-fopenmp`.

