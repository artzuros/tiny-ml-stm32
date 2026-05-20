#include "board_setup.h"

// To get the model 
#include "sine_model.h"

#define DO_FOREVER          while(1) // I like this than loop or while(1) for an infinite loop
#define ONE_CYCLE           360 // 1 cycle is 360 degrees
#define PI                  2.f * 3.14159265359f
#define TENSOR_ARENA_SIZE   (2 * 1024) // 2KB for intermediate tensors
// The optimal tensor value is determined by trial and error.

#define convert_sine_to_percentage(y) ((y - (-1)) * (100 / (1 - (-1))))

// The necessary tensorflowlite-micro library 
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"

int main(void) {
    // Initialize hardware peripherals
    HAL_Init();
    init_GPIO_pins();
    init_UART2();
    init_TIM2();

    // Load the TFLite model
    const tflite::Model* model = tflite::GetModel(sine_model);
    if (model->version() != TFLITE_SCHEMA_VERSION) {
        UART_printf("The model version of %d does not match the version of the schema of version %d", model->version(), TFLITE_SCHEMA_VERSION);
    }

    // Register only the operations our model uses
    tflite::MicroMutableOpResolver<2> resolver;
    if (resolver.AddFullyConnected() != kTfLiteOk || resolver.AddRelu() != kTfLiteOk) {
        UART_printf("Failed to add all the ops.");
        return -1;
    }

    // Allocate tensor arena (16-byte aligned for ARM Cortex-M)
    alignas(16) uint8_t tensor_arena[TENSOR_ARENA_SIZE];

    tflite::MicroInterpreter static_interpreter(model, resolver, tensor_arena, TENSOR_ARENA_SIZE);
    tflite::MicroInterpreter* interpreter = &static_interpreter;
    if (interpreter->AllocateTensors() != kTfLiteOk) {
        UART_printf("Failed to allocate tensors.\n");
        return -1;
    }

    // Get input and output tensor pointers
    TfLiteTensor* input = interpreter->input(0);
    TfLiteTensor* output = interpreter->output(0);

    DO_FOREVER{
        for(int i=0; i<ONE_CYCLE; i++) {
            uint32_t start_ms = HAL_GetTick();

            // Convert angle to radians and set as input
            float x = (float) i / ONE_CYCLE * PI;
            input->data.f[0] = x;

            // Run inference
            if (interpreter->Invoke() != kTfLiteOk) {
                UART_printf("Failed to invoke for sin(%d) deg", x);
                continue;
            }

            float y = output->data.f[0];
            analogWrite((uint8_t)convert_sine_to_percentage(y));
            
            // The float is converted to int, because I couldn't float to print with %f
            // Working with float is stressful :(
            float y_val = y;
            int int_part = (int)y_val;
            int frac_part = (int)((y_val - int_part) * 10000);
            if (frac_part < 0) frac_part = -frac_part;

            UART_printf("sin(%3d°) = %d.%04d - [%ums]\n", i, int_part, frac_part, (uint32_t)(HAL_GetTick() - start_ms));
            // UART_printf("sin(%3d°) = %2d.%4d - [%ums]\n", i, (int)y, (int)(y*10000)%10000, (uint32_t)HAL_GetTick() - start_ms);
        }
    }
}