// Board: AI Thinker ESP32-CAM
#include <WiFi.h>
#include "esp_camera.h"
#include "esp_http_server.h"
#define FLASH 4

esp_err_t stream(httpd_req_t *r){
  httpd_resp_set_type(r,"multipart/x-mixed-replace;boundary=f");
  char head[80];
  while(true){
    camera_fb_t *fb=esp_camera_fb_get();
    if(!fb) return ESP_FAIL;
    int n=snprintf(head,sizeof(head),"
--f
Content-Type: image/jpeg
Content-Length: %u

",(unsigned)fb->len);
    esp_err_t e=httpd_resp_send_chunk(r,head,n);
    if(e==ESP_OK) e=httpd_resp_send_chunk(r,(const char*)fb->buf,fb->len);
    esp_camera_fb_return(fb);
    if(e!=ESP_OK) return e;
  }
}
esp_err_t flash(httpd_req_t *r){
  char q[16],v[4]="0";
  if(httpd_req_get_url_query_str(r,q,sizeof(q))==ESP_OK) httpd_query_key_value(q,"v",v,sizeof(v));
  analogWrite(FLASH,v[0]=='1'?80:0);
  return httpd_resp_sendstr(r,"ok");
}
void serve(int port,const char *path,esp_err_t (*fn)(httpd_req_t*)){
  httpd_config_t c=HTTPD_DEFAULT_CONFIG();
  c.server_port=port; c.ctrl_port=32768+port;
  httpd_handle_t h=NULL;
  httpd_uri_t u={}; u.uri=path; u.method=HTTP_GET; u.handler=fn;
  if(httpd_start(&h,&c)==ESP_OK) httpd_register_uri_handler(h,&u);
}
void setup(){
  pinMode(FLASH,OUTPUT);
  camera_config_t c={};
  c.pin_pwdn=32; c.pin_reset=-1; c.pin_xclk=0; c.pin_sccb_sda=26; c.pin_sccb_scl=27;
  c.pin_d7=35; c.pin_d6=34; c.pin_d5=39; c.pin_d4=36; c.pin_d3=21; c.pin_d2=19; c.pin_d1=18; c.pin_d0=5;
  c.pin_vsync=25; c.pin_href=23; c.pin_pclk=22;
  c.xclk_freq_hz=20000000; c.ledc_timer=LEDC_TIMER_1; c.ledc_channel=LEDC_CHANNEL_2;
  c.pixel_format=PIXFORMAT_JPEG; c.frame_size=FRAMESIZE_QVGA; c.jpeg_quality=20;
  c.fb_count=psramFound()?2:1;
  c.fb_location=psramFound()?CAMERA_FB_IN_PSRAM:CAMERA_FB_IN_DRAM;
  if(esp_camera_init(&c)!=ESP_OK){delay(2000); ESP.restart();}
  sensor_t *s = esp_camera_sensor_get();
  if(s){
    s->set_vflip(s, 1);    // 1 = flip vertically, 0 = normal
    s->set_hmirror(s, 1);  // 1 = mirror horizontally, 0 = normal
  }
  WiFi.config(IPAddress(192,168,4,50),IPAddress(192,168,4,1),IPAddress(255,255,255,0));
  WiFi.begin("SmartCar","12345678");   // same as car.ino
  WiFi.setAutoReconnect(true);
  serve(80,"/flash",flash);
  serve(81,"/stream",stream);
}
void loop(){delay(1000);}
