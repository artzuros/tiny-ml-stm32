# STM32F401RE TinyML Sine Wave Predictor

This project demonstrates the deployment of a TensorFlow Lite Micro neural network on an **STM32F401RE** microcontroller to predict sine wave values and control an LED with a sinusoidal brightness pattern.

## 📋 Overview

Embedded AI (TinyML) brings machine learning to resource-constrained devices. This project showcases:

- **Local inference** – No cloud connectivity required
- **Ultra-low latency** – ~15ms per prediction
- **Real-time visualization** – LED brightness follows a sine wave
- **Debug output** – Serial monitor displays predicted values

The neural network was trained in Python (TensorFlow) to approximate `y = sin(x)` with added noise, then converted to TensorFlow Lite Micro and deployed on an STM32F401RE Nucleo board.

---

## 🛠️ Hardware Requirements

- **STM32F401RE** Nucleo development board (or compatible)
- USB Mini cable
- Computer with Windows/macOS/Linux

> **Note:** The code can be adapted for other ARM Cortex-M boards (STM32L4, STM32F4 series, etc.).

---

## 💻 Software Requirements

- **VS Code** with [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode)
- **Python 3.8+** (for model training)
- **TensorFlow 2.x** and supporting libraries

---

## 📁 Project Structure

This should be the resulting project structure if you follow step by step:

```
tiny-ml-stm32/
├── include/
│   ├── board_setup.h
│   ├── sine_model.h
│   └── README
├── lib/
│   └── tflm_tree/
│       ├── signal/
│       ├── tensorflow/
│       │   └── lite/
│       └── third_party/
├── src/
│   ├── board_setup.cpp
│   └── main.cpp
├── test/
├── tflite-micro/
│   ├── ci/
│   ├── data/
│   ├── docs/
│   ├── python/
│   ├── signal/
│   ├── tensorflow/
│   │   └── lite/
│   │       ├── micro/
│   │       ├── python/
│   │       ├── schema/
│   │       └── tools/
│   └── third_party/
└── sin-wave-project/
    ├── include/
    ├── lib/
    ├── src/
    └── platformio.ini
```

---

## 🔧 Setup Instructions

### Create Conda Environment

```bash
conda create -n tflite_micro_env 
conda activate tflite_micro_env

pip install numpy tensorflow matplotlib
```

### Train the Model

Open `playground.ipynb` (create one or download from the repository) and run the cells. You will have a `sine_model.h` file at the end.

### Create PlatformIO Project

1. Open VS Code and access the PlatformIO Home (click the alien icon in the activity bar)
2. Select **New Project** and name it `sin-wave-project`
3. Configure with these settings:
   - **Board:** STM32F401RE
   - **Framework:** STM32Cube
   - **Location:** Choose the root directory of this repo

This should create:

```
tiny-ml-stm32/
└── sin-wave-project/
    ├── include/        # Header files
    ├── lib/            # Library dependencies
    ├── src/            # Source files
    └── platformio.ini  # Build configuration
```

### Build TensorFlow Lite Micro

Since TFLite Micro isn't available as a standard library, build it from source:

```bash
# Clone the repository (from your project directory)
git clone https://github.com/tensorflow/tflite-micro.git --depth 1

# Build for Cortex-M4
cd tflite-micro
make -f tensorflow/lite/micro/tools/make/Makefile \
  TARGET=cortex_m_generic \
  TARGET_ARCH=cortex-m4 \
  microlite

# From the tflite-micro directory, generate the library tree
python3 \
  tensorflow/lite/micro/tools/project_generation/create_tflm_tree.py \
  ../lib/tflm_tree
```

### Add Project Files

1. Copy the `platformio.ini` file from the repository and paste it in your own file
2. Copy `board_setup.h` to `./sin-wave-project/include/`
3. Copy `board_setup.cpp` to `./sin-wave-project/src/`
4. Copy `sine_model.h` to the `include` folder (where `board_setup.h` is located)
5. Copy `main.cpp` to `./sin-wave-project/src/`

---

## 🚀 Build and Upload

1. Connect your STM32F401RE board via USB
2. In VS Code, click the **✓** (checkmark) to compile
3. Click the **→** (arrow) to upload to the board

---

## 🔌 Hardware Connections

| Component | Pin | Function                    |
| --------- | --- | --------------------------- |
| LED       | PA5 | PWM output (TIM2 CH1)       |
| UART TX   | PA2 | Serial debug output         |
| UART RX   | PA3 | Serial input (optional)     |

> **Note:** The onboard LED (LD2) on the Nucleo board is connected to PA5 by default.

---
## 📊 Expected Output

### Serial Monitor (115200 baud):

```
sin(  0°) = 0.0000 - [12ms]
sin(  1°) = 0.0174 - [13ms]
sin(  2°) = 0.0348 - [12ms]
...
sin( 90°) = 1.0000 - [13ms]
...
sin(359°) = -0.0174 - [12ms]
```

### Visual Behavior:

- The onboard LED will smoothly increase and decrease brightness following a sine wave pattern
- Each full cycle takes approximately 360 × 15ms ≈ 5.4 seconds

---

## 🧠 Model Architecture

```
Input (1) → Dense(32, ReLU) → Dense(16, ReLU) → Output (1)
```

- **Input:** Angle in radians (0 to 2π)
- **Output:** Predicted sin(x) value (-1 to 1)
- **Loss function:** Mean Squared Error (MSE)
- **Optimizer:** Adam

---

## 🔧 Troubleshooting

| Issue                           | Solution                                                   |
| ------------------------------- | ---------------------------------------------------------- |
| `TF_LITE_STATIC_MEMORY` error | Ensure the flag is added in `platformio.ini`             |
| Model version mismatch          | Retrain model or update schema version                     |
| No serial output                | Check baud rate (115200) and UART connections              |
| LED doesn't dim smoothly        | Verify PWM frequency; adjust `Period` in `init_TIM2()` |
| Compilation errors              | Ensure tflm_tree is correctly generated and paths match    |

---

## 📈 Performance Metrics

| Metric            | Value    |
| ----------------- | -------- |
| Model size        | ~3 KB    |
| RAM usage (arena) | 2 KB     |
| Inference time    | 12-15 ms |
| Prediction MAE    | ~0.02    |

---

## 📚 References

- [TensorFlow Lite Micro](https://www.tensorflow.org/lite/micro)
- [STM32F401RE Datasheet](https://www.st.com/en/microcontrollers-microprocessors/stm32f401re.html)
- [Original Article](https://medium.com/@matthiasbusoye/getting-started-with-embedded-ai-tinyml-stm32-nucleo-l476rg-with-tensorflow-lite-micro)
- [PlatformIO Documentation](https://docs.platformio.org/)

---

## 📝 License

This project is open-source and available under the MIT License.

---

## 🙏 Acknowledgments

- Original tutorial and code by Opegbemi Matthias Busoye
- TensorFlow Lite Micro team
- STMicroelectronics for HAL libraries

---

## 📬 Contact

For questions or feedback, please open an issue on GitHub or reach out via email.
