## Building with CLion

1. Open CLion.
2. Select **Open** and choose the ADC project folder.
3. Allow CLion to load the `CMakeLists.txt` file.
4. Select **Build → Build Project**.
5. Open **Run → Edit Configurations**.
6. Enter `adc_sensor_log.bin` in the Program arguments field.
7. Set the working directory to the folder containing the binary dataset.
8. Click **Run** to execute the program.

## Building with GCC

Compile the project using:

```bash
gcc -std=c99 main.c adc.c io.c stats.c -o ADC -lm
```

Run the program using:

```bash
./ADC adc_sensor_log.bin
```

On Windows, run:

```bash
ADC.exe adc_sensor_log.bin
```

## GitHub Repository

Repository:

https://github.com/PramodhiR/ADC
