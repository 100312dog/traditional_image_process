#include "dl_image_jpeg.hpp"
#include "dl_image_process.hpp"
#include "esp_log.h"
#include "quirc.h"
#include "freertos/FreeRTOS.h"

extern const uint8_t qrcode_jpg_start[] asm("_binary_qrcode_jpg_start");
extern const uint8_t qrcode_jpg_end[] asm("_binary_qrcode_jpg_end");

void task(void *args)
{
    dl::image::jpeg_img_t jpeg_img = {.data = (void *)qrcode_jpg_start,
                                      .data_len = (size_t)(qrcode_jpg_end - qrcode_jpg_start)};
    auto color = dl::image::sw_decode_jpeg(jpeg_img, dl::image::DL_IMAGE_PIX_TYPE_RGB888);
    struct quirc *qr = quirc_new();
    quirc_resize(qr, 240, 240);
    uint8_t *data = quirc_begin(qr, NULL, NULL);
    dl::image::ImageTransformer T;
    dl::image::img_t gray = {.data = data, .width = 240, .height = 240, .pix_type = dl::image::DL_IMAGE_PIX_TYPE_GRAY};
    T.set_src_img(color).set_dst_img(gray).transform();
    quirc_end(qr);
    int num_codes = quirc_count(qr);
    for (int i = 0; i < num_codes; i++) {
        struct quirc_code code;
        struct quirc_data data;
        quirc_decode_error_t err;
        quirc_extract(qr, i, &code);
        err = quirc_decode(&code, &data);
        if (err == QUIRC_ERROR_DATA_ECC) {
            quirc_flip(&code);
            err = quirc_decode(&code, &data);
        }
        if (!err) {
            ESP_LOGI("qrcode", "%s", data.payload);
        }
    }
    quirc_destroy(qr);
    heap_caps_free(color.data);
    vTaskDelete(NULL);
}

extern "C" void app_main(void)
{
    xTaskCreate(task, nullptr, 25000, nullptr, 5, nullptr);
}
