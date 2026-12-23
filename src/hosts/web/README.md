# Веб-хост Нерпы

## Установка на Arch Linux

```sh
sudo pacman -Syu --needed cmake make git python
git clone https://github.com/emscripten-core/emsdk.git "$HOME/emsdk"
"$HOME/emsdk/emsdk" install 6.0.11
"$HOME/emsdk/emsdk" activate 6.0.11
```

## Сборка

Из корня репозитория прошивки один раз настроить сборку и указать каталог редактора. Если репозитории лежат в другом месте, подставить свой путь к `public/nerpa-vm`.

```sh
source "$HOME/emsdk/emsdk_env.sh"
emcmake cmake -S src/hosts/web -B build/web -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$PWD/../huinya/public/nerpa-vm"
```

Дальше CMake берёт путь из кэша `build/web/`. Для пересборки и копирования обоих файлов достаточно одной команды.

```sh
cmake --build build/web --target install
```

Редактор раздаёт `nerpa_web.mjs` и `nerpa_web.wasm` из `/nerpa-vm/`. Каталоги `build/` в прошивке и `public/nerpa-vm/` в редакторе исключены из Git. После удаления `build/web/` настройку нужно выполнить заново.

## Подключение

В Web Worker импортировать фабрику по умолчанию из `nerpa_web.mjs` и вызвать её с `{ print: onLog, nerpaReadInput }`. `onLog` получает строки журнала. `nerpaReadInput(pin, analog, value)` возвращает Promise со значением пина. Шаг ждёт его завершения.

| Вызов | Результат |
| --- | --- |
| `vm.ccall("nerpa_load_program", "number", ["string"], [text])` | `1` — программа загружена, `-1` — ошибка. Загрузка сбрасывает виртуальные пины. |
| `await vm.ccall("nerpa_step", "number", [], [], { async: true })` | Один шаг или проверка активной задержки. `1` — можно продолжать вызывать шаги, `0` — исполнение остановлено, `-1` — ошибка. |
| `vm.ccall("nerpa_last_error", "string", [], [])` | Сообщение после ошибки. |

Вызовы шага можно группировать небольшими порциями, возвращая управление Worker между ними. Веб-хост хранит режимы и значения пинов в памяти. При чтении предлагается последнее записанное значение или ноль.

Для аналоговых пинов аргумент value и результат nerpaReadInput должны быть целыми числами от 0 до 4095 включительно.
