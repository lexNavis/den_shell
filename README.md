# den_shell

Собственная реализация командной оболочки на языке C с набором утилит.

## Команды и флаги

### den_ls - список файлов
den_ls                # простой вывод  
den_ls -a             # показать скрытые файлы  
den_ls -l             # подробный список  
den_ls -R             # рекурсивный обход  
den_ls -F             # пометить типы файлов  
den_ls -laRF          # комбинация флагов  

### den_cat - вывод файлов
den_cat file.txt       # вывод файла  
den_cat -n file.txt    # с нумерацией строк  
den_cat file1 file2    # конкатенация файлов  

### den_killall - завершение процессов  
den_killall firefox           # SIGTERM процессам firefox 
den_killall -v chrome         # подробный вывод  
den_killall -s 9 process      # SIGKILL вместо SIGTERM  
den_killall -s KILL process   # то же самое  
den_killall -i tail          # интерактивный режим  
den_killall -v -s TERM bash  # комбинация флагов  

### den_nice - управление приоритетами
den_nice -n 5 process    # установить приоритет  
den_nice process         # показать текущий приоритет  

## Сборка и запуск

# Собрать всё
make all  

# Запустить оболочку  
./den_shell  

# Или использовать команды напрямую
./den_ls -la  
./den_killall -v firefox 

## Особенности

- Безопасность: Проверка прав доступа при завершении процессов
- Интерактивность: Подтверждение для каждого процесса в killall  
- Гибкость: Комбинирование флагов командной строки
- Обработка ошибок: Понятные сообщения при проблемах

## Структура проекта

den_shell/   
├── den_shell.c     # Основная оболочка  
├── den_ls.c        # Аналог ls  
├── den_cat.c       # Аналог cat  
├── den_killall.c   # Аналог killall  
├── den_nice.c      # Аналог nice  
├── utils.[ch]      # Общие функции  
└── Makefile        # Сборка  

---
Лабораторная работа №2 - Операционные системы
