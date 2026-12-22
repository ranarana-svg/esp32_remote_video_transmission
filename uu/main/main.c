// #include <stdio.h>
// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "driver/gpio.h"
// #include "esp_camera.h"

// // 按你这张原理图
// #define CAM_PIN_PWDN    -1
// #define CAM_PIN_RESET   1
// #define CAM_PIN_XCLK    15
// #define CAM_PIN_SIOD    4
// #define CAM_PIN_SIOC    5

// #define CAM_PIN_D0      11  // Y2
// #define CAM_PIN_D1       9  // Y3
// #define CAM_PIN_D2       8  // Y4
// #define CAM_PIN_D3      10  // Y5
// #define CAM_PIN_D4      12  // Y6
// #define CAM_PIN_D5      18  // Y7
// #define CAM_PIN_D6      17  // Y8
// #define CAM_PIN_D7      16  // Y9

// #define CAM_PIN_VSYNC    6
// #define CAM_PIN_HREF     7
// #define CAM_PIN_PCLK    13

// static camera_config_t camera_config = {
//     .pin_pwdn  = CAM_PIN_PWDN,
//     .pin_reset = CAM_PIN_RESET,
//     .pin_xclk = CAM_PIN_XCLK,
//     .pin_sccb_sda = CAM_PIN_SIOD,
//     .pin_sccb_scl = CAM_PIN_SIOC,

//     .pin_d7 = CAM_PIN_D7,
//     .pin_d6 = CAM_PIN_D6,
//     .pin_d5 = CAM_PIN_D5,
//     .pin_d4 = CAM_PIN_D4,
//     .pin_d3 = CAM_PIN_D3,
//     .pin_d2 = CAM_PIN_D2,
//     .pin_d1 = CAM_PIN_D1,
//     .pin_d0 = CAM_PIN_D0,
//     .pin_vsync = CAM_PIN_VSYNC,
//     .pin_href = CAM_PIN_HREF,
//     .pin_pclk = CAM_PIN_PCLK,

//     .xclk_freq_hz = 20000000,
//     .ledc_timer = LEDC_TIMER_0,
//     .ledc_channel = LEDC_CHANNEL_0,

//     .pixel_format = PIXFORMAT_JPEG,
//     .frame_size = FRAMESIZE_QVGA, // 先用 QVGA 试通，稳定再放大
//     .jpeg_quality = 20,
//     .fb_count = 1,
//     .grab_mode = CAMERA_GRAB_LATEST,
//     .jpeg_buffer_size = 0
// };

// /*
//  * The JPEG frame buffer size can be set independently of frame_size, for
//  * example:
//  *
//  *     .frame_size = FRAMESIZE_UXGA,
//  *     .jpeg_buffer_size = 128 * 1024,
//  *
//  * Set jpeg_buffer_size to 0 to use the default size derived from frame_size or
//  * CONFIG_CAMERA_JPEG_MODE_FRAME_SIZE.
//  */

// esp_err_t camera_init(){
//     //power up the camera if PWDN pin is defined
//     // if(CAM_PIN_PWDN != -1){
//     //     pinMode(CAM_PIN_PWDN, OUTPUT);
//     //     digitalWrite(CAM_PIN_PWDN, LOW);
//     // }

//     //initialize the camera
//     esp_err_t err = esp_camera_init(&camera_config);
//     if (err != ESP_OK) {
//         printf("Camera Init Failed");
//         return err;
//     }

//     return ESP_OK;
// }

// esp_err_t camera_capture(){
//     //acquire a frame
//     camera_fb_t * fb = esp_camera_fb_get();
//     if (!fb) {
//         printf("Camera Capture Failed");
//         return ESP_FAIL;
//     }
//     //replace this with your own function
//     // process_image(fb->width, fb->height, fb->format, fb->buf, fb->len);
//     printf("image len is %d,width is %d,height is %d\r\n",fb->len,fb->width,fb->height);
//     int l=fb->len;
//     for(int i=0;i<l;i++){
//         printf("%02x ",fb->buf[i]);
//     }
//     printf("\r\n");
//     //return the frame buffer back to the driver for reuse
//     esp_camera_fb_return(fb);
//     return ESP_OK;
// }






// void app_main(void)
// {
//     camera_init();
//     while(1){
//         camera_capture();
//     }
//     // gpio_config();
// }
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_http_server.h"
#include "esp_camera.h"

// ============ 改成你自己的 WiFi ============
#define WIFI_SSID     "ZQB"
#define WIFI_PASS     "88888888"
// ==========================================

static const char *TAG = "cam_stream";
static EventGroupHandle_t s_wifi_event_group;
#define WIFI_CONNECTED_BIT BIT0

// ---------------- 摄像头引脚 ----------------
#define CAM_PIN_PWDN    -1
#define CAM_PIN_RESET   1
#define CAM_PIN_XCLK    15
#define CAM_PIN_SIOD    4
#define CAM_PIN_SIOC    5

#define CAM_PIN_D0      11
#define CAM_PIN_D1      9
#define CAM_PIN_D2      8
#define CAM_PIN_D3      10
#define CAM_PIN_D4      12
#define CAM_PIN_D5      18
#define CAM_PIN_D6      17
#define CAM_PIN_D7      16

#define CAM_PIN_VSYNC   6
#define CAM_PIN_HREF    7
#define CAM_PIN_PCLK    13

static camera_config_t camera_config = {
    .pin_pwdn  = CAM_PIN_PWDN,
    .pin_reset = CAM_PIN_RESET,
    .pin_xclk  = CAM_PIN_XCLK,
    .pin_sccb_sda = CAM_PIN_SIOD,
    .pin_sccb_scl = CAM_PIN_SIOC,

    .pin_d7 = CAM_PIN_D7,
    .pin_d6 = CAM_PIN_D6,
    .pin_d5 = CAM_PIN_D5,
    .pin_d4 = CAM_PIN_D4,
    .pin_d3 = CAM_PIN_D3,
    .pin_d2 = CAM_PIN_D2,
    .pin_d1 = CAM_PIN_D1,
    .pin_d0 = CAM_PIN_D0,
    .pin_vsync = CAM_PIN_VSYNC,
    .pin_href  = CAM_PIN_HREF,
    .pin_pclk  = CAM_PIN_PCLK,

    .xclk_freq_hz = 20000000,
    .ledc_timer   = LEDC_TIMER_0,
    .ledc_channel = LEDC_CHANNEL_0,

    .pixel_format = PIXFORMAT_JPEG,
    .frame_size   = FRAMESIZE_QVGA,   // 先 QVGA 跑通，稳了再改 VGA/SVGA
    .jpeg_quality = 12,               // 0-63，越小画质越好，10-15 适合流媒体
    .fb_count     = 1,                // 有 PSRAM 且已开启时可改为 2
    .grab_mode    = CAMERA_GRAB_LATEST,
};

// ---------------- WiFi 事件处理 ----------------
static void wifi_event_handler(void *arg, esp_event_base_t event_base,
                               int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGW(TAG, "WiFi 断开，重连中...");
        esp_wifi_connect();   // 自动重连
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "拿到 IP: " IPSTR, IP2STR(&event->ip_info.ip));
        xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
    }
}

static void wifi_init_sta(void)
{
    s_wifi_event_group = xEventGroupCreate();
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                               &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP,
                                               &wifi_event_handler, NULL));

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS,
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());

    // 等待连接成功
    xEventGroupWaitBits(s_wifi_event_group, WIFI_CONNECTED_BIT,
                        pdFALSE, pdTRUE, portMAX_DELAY);
}

// ---------------- HTTP 处理 ----------------

// 首页：一个简单的播放页面
static esp_err_t index_handler(httpd_req_t *req)
{
    const char *html =
        "<html><head><meta charset='utf-8'>"
        "<title>ESP32-S3 Camera</title></head>"
        "<body style='background:#111;text-align:center'>"
        "<h2 style='color:#eee'>ESP32-S3 实时视频</h2>"
        "<img src='/stream' style='max-width:100%'>"
        "</body></html>";
    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, html, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

// 单帧抓拍：http://ip/capture
static esp_err_t capture_handler(httpd_req_t *req)
{
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb) {
        httpd_resp_send_500(req);
        return ESP_FAIL;
    }
    httpd_resp_set_type(req, "image/jpeg");
    httpd_resp_send(req, (const char *)fb->buf, fb->len);
    esp_camera_fb_return(fb);
    return ESP_OK;
}

// MJPEG 视频流：http://ip/stream
#define BOUNDARY "123456789000000000000987654321"
static esp_err_t stream_handler(httpd_req_t *req)
{
    camera_fb_t *fb = NULL;
    esp_err_t res = ESP_OK;
    char part_header[128];

    httpd_resp_set_type(req, "multipart/x-mixed-replace;boundary=" BOUNDARY);
    httpd_resp_set_hdr(req, "Cache-Control", "no-cache, private");
    httpd_resp_set_hdr(req, "Pragma", "no-cache");

    // 发送起始 boundary
    res = httpd_resp_send_chunk(req, "--" BOUNDARY "\r\n", strlen("--" BOUNDARY "\r\n"));

    while (res == ESP_OK) {
        fb = esp_camera_fb_get();
        if (!fb) {
            ESP_LOGE(TAG, "取帧失败");
            res = ESP_FAIL;
            break;
        }

        // 每帧前发送 part 头
        int hlen = snprintf(part_header, sizeof(part_header),
            "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
            (unsigned)fb->len);
        res = httpd_resp_send_chunk(req, part_header, hlen);

        if (res == ESP_OK) {
            // 发送 JPEG 数据本体
            res = httpd_resp_send_chunk(req, (const char *)fb->buf, fb->len);
        }
        esp_camera_fb_return(fb);

        if (res == ESP_OK) {
            // 帧结束 boundary
            res = httpd_resp_send_chunk(req, "\r\n--" BOUNDARY "\r\n",
                                        strlen("\r\n--" BOUNDARY "\r\n"));
        }

        // 客户端关闭页面时 send_chunk 会返回错误，循环自然退出
    }

    if (res != ESP_OK) {
        ESP_LOGI(TAG, "流结束（客户端断开）");
    }
    return res;
}

static void start_webserver(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.server_port = 80;
    config.ctrl_port = 32768;
    // 流式传输建议加大栈和超时
    config.stack_size = 8192;
    config.send_wait_timeout = 30;
    config.recv_wait_timeout = 30;
    config.max_uri_handlers = 8;

    httpd_handle_t server = NULL;
    if (httpd_start(&server, &config) == ESP_OK) {
        httpd_uri_t uri_index  = { .uri = "/",        .method = HTTP_GET, .handler = index_handler,  .user_ctx = NULL };
        httpd_uri_t uri_stream = { .uri = "/stream",  .method = HTTP_GET, .handler = stream_handler, .user_ctx = NULL };
        httpd_uri_t uri_cap    = { .uri = "/capture", .method = HTTP_GET, .handler = capture_handler,.user_ctx = NULL };

        httpd_register_uri_handler(server, &uri_index);
        httpd_register_uri_handler(server, &uri_stream);
        httpd_register_uri_handler(server, &uri_cap);
        ESP_LOGI(TAG, "HTTP 服务已启动");
    }
}

// ---------------- 摄像头初始化 ----------------
static esp_err_t camera_init(void)
{
    esp_err_t err = esp_camera_init(&camera_config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "摄像头初始化失败: 0x%x", err);
        return err;
    }
    return ESP_OK;
}

void app_main(void)
{
    // NVS 是 WiFi 必须的
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(camera_init());
    wifi_init_sta();
    start_webserver();

    // 到这里 IP 已打印在日志里，主循环不需要一直抓帧打印了
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}