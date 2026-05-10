Проект сделан на С++23
Я тестировал на кланге и гцц на последних версиях на wsl 2 ubuntu.
Сборка:

cmake --preset release
cmake --build --preset release

тесты: 
ctest --test-dir ./build/release/tests
или 
 ./build/release/tests/yadro-tape-tests

Реализовано два вида merge sort. 
Один с многопоточностью для скрытия задержки IO операций, другой однопоточный.э

Используются gtest и rapidcheck для простых тестов и property-based

У меня ssd на компютере и я получил данное ускорение при сравнении многопоточной версии и не многопоточной: 

[Perf] MergeSorter (file) elements=100000 block=256 took 169 ms
[Perf] MergeSorter (file) elements=100000 block=1024 took 164 ms
[Perf] MergeSorter (file) elements=1000000 block=1024 took 1605 ms
[Perf] MergeSorter (file) elements=1000000 block=4096 took 1579 ms

[Perf] ThreadSorter (file) elements=100000 block=256 took 153 ms
[Perf] ThreadSorter (file) elements=100000 block=1024 took 98 ms
[Perf] ThreadSorter (file) elements=1000000 block=1024 took 1033 ms
[Perf] ThreadSorter (file) elements=1000000 block=4096 took 891 ms

Здесь видно что скорость у многопоточной версии получилась быстрее раза в полтора. 

Если у вас жесткий диск, у вас вероятно будет медленнее из-за перемещения шпинделя постоянного.
