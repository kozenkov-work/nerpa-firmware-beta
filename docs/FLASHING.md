# Сборка и прошивка ESP32

Инструкция предназначена для текущего проекта Nerpa на ESP32 с ESP-IDF 6.1. Все команды выполняются из корня репозитория.

## 1. Подготовка

Подключите плату к компьютеру по USB. Обычно появляется порт `/dev/ttyUSB0` или `/dev/ttyACM0`.

Скрипт `esp32.sh` активирует ESP-IDF через `~/.espressif/tools/activate_idf_v6.1.sh`. Если среда установлена в другом месте, укажите путь к скрипту активации:

```bash
export IDF_ACTIVATE_SCRIPT=/путь/к/activate_idf_v6.1.sh
```

## 2. Сборка прошивки

```bash
./esp32.sh build
```

Успешное завершение подтверждается сообщением `Project build complete`.

## 3. Прошивка платы

Для порта `/dev/ttyUSB0`:

```bash
./esp32.sh -p /dev/ttyUSB0 flash
```

Если плата использует другой порт, замените `/dev/ttyUSB0` на него.

## 4. Просмотр вывода UART

После прошивки:

```bash
./esp32.sh -p /dev/ttyUSB0 monitor
```

Для выхода из монитора нажмите `Ctrl+]`.

Сборку, прошивку и запуск монитора можно объединить:

```bash
./esp32.sh -p /dev/ttyUSB0 flash monitor
```

## Возможные проблемы

- **Порт не найден:** проверьте USB-кабель и появление `/dev/ttyUSB*` или `/dev/ttyACM*` после подключения платы.
- **Нет доступа к порту:** проверьте права пользователя на последовательный порт; не меняйте конфигурацию проекта ради решения этой проблемы.
- **Плата не входит в режим загрузки:** при появлении запроса от esptool удерживайте `BOOT`, кратко нажмите `RESET`, затем отпустите `BOOT`.

Программы Nerpa загружаются с SD-карты отдельно. Изменение программы на SD-карте не требует повторной прошивки ESP32.

## ESP32-S3 layout-v2

Use separate build and configuration paths to keep Classic settings intact.
Run from the repository root.

```sh
bash esp32.sh -B "$PWD/build/esp32s3" -D IDF_TARGET=esp32s3 -D SDKCONFIG="$PWD/build/esp32s3.sdkconfig" build
```

Classic keeps the default `bash esp32.sh build` command.
