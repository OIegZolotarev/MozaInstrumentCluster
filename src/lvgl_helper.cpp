#include <Arduino.h>
#include "lvgl_helper.h"
#include "arduino_gfx.h"

lv_disp_draw_buf_t draw_buf;
lv_color_t *disp_draw_buf;
lv_disp_drv_t disp_drv;

uint32_t screenWidth;
uint32_t screenHeight;
uint32_t bufSize;


lv_obj_t *label;


/* Display flushing */
void my_disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{

  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);

  extern  Arduino_NV3041A *g;

  
  g->startWrite();
  g->setAddrWindow(area->x1, area->y1, w, h);
  g->writePixels((uint16_t *)&color_p->full, w * h);  
  g->endWrite();
  
  //delayMicroseconds(50);
  lv_disp_flush_ready(disp_drv); // <- обязательно!
}

/*Read the touchpad*/
void my_touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data)
{
  // if (touch_has_signal())
  // {
  //   if (touch_touched())
  //   {
  //     data->state = LV_INDEV_STATE_PR;

  //     /*Set the coordinates*/
  //     data->point.x = touch_last_x;
  //     data->point.y = touch_last_y;
  //   }
  //   else if (touch_released())
  //   {
  //     data->state = LV_INDEV_STATE_REL;
  //   }
  // }
  // else
  // {
  //   data->state = LV_INDEV_STATE_REL;
  // }
}

void lvgl_alloc_buffers()
{
    screenWidth = 480;
  screenHeight = 272;

#ifdef DIRECT_RENDER_MODE
  bufSize = screenWidth * screenHeight;
#else
  bufSize = screenWidth * 11;
#endif


#if defined(DIRECT_RENDER_MODE) && (defined(CANVAS) || defined(RGB_PANEL) || defined(DSI_PANEL))
  disp_draw_buf = (lv_color_t *)gfx->getFramebuffer();
#else  // !(defined(DIRECT_RENDER_MODE) && (defined(CANVAS) || defined(RGB_PANEL) || defined(DSI_PANEL)))
  disp_draw_buf = (lv_color_t *)heap_caps_malloc(bufSize, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!disp_draw_buf)
  {
    // remove MALLOC_CAP_INTERNAL flag try again
    disp_draw_buf = (lv_color_t *)heap_caps_malloc(bufSize , MALLOC_CAP_8BIT );
  }


#endif // !(defined(DIRECT_RENDER_MODE) && (defined(CANVAS) || defined(RGB_PANEL) || defined(DSI_PANEL)))



  if (!disp_draw_buf)
  {
    Serial.println("LVGL disp_draw_buf allocate failed!");
    Serial.printf("heap_caps_get_free_size(MALLOC_CAP_8BIT) = %d, buf_size = %d\n", heap_caps_get_free_size( MALLOC_CAP_8BIT ), bufSize );
    Serial.printf("heap_caps_get_free_size( MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) = %d, buf_size = %d\n", heap_caps_get_free_size( MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT ), bufSize );
    Serial.printf("heap_caps_get_largest_free_block(MALLOC_CAP_8BIT) = %d", heap_caps_get_largest_free_block(MALLOC_CAP_8BIT));
  }
  else
  {
      Serial.println("LVGL buffer allocated :)");
  }
}

void lvgl_init()
{
  lvgl_alloc_buffers();
  lv_init();

#if LV_USE_LOG != 0
  lv_log_register_print_cb(my_print); /* register print function for debugging */
#endif


  if (disp_draw_buf)
  {
    lv_disp_draw_buf_init(&draw_buf, disp_draw_buf, NULL, bufSize);

    /* Initialize the display */
    lv_disp_drv_init(&disp_drv);
    /* Change the following line to your display resolution */
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
#ifdef DIRECT_RENDER_MODE
    disp_drv.direct_mode = true;
#endif
    lv_disp_drv_register(&disp_drv);

    /* Initialize the (dummy) input device driver */
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);

    /* Option 1: Create simple label */
    label = lv_label_create(lv_scr_act());
    lv_label_set_text(label, "Hello Arduino! (V" GFX_STR(LVGL_VERSION_MAJOR) "." GFX_STR(LVGL_VERSION_MINOR) "." GFX_STR(LVGL_VERSION_PATCH) ")");
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    /* Option 2: Try an example. See all the examples
     * online: https://docs.lvgl.io/master/examples.html
     * source codes: https://github.com/lvgl/lvgl/tree/e7f88efa5853128bf871dde335c0ca8da9eb7731/examples */
    // lv_example_btn_1();

    /* Option 3: Or try out a demo. Don't forget to enable the demos in lv_conf.h. E.g. LV_USE_DEMOS_WIDGETS*/
    // lv_demo_widgets();
    // lv_demo_benchmark();
    // lv_demo_keypad_encoder();
    // lv_demo_music();
    // lv_demo_stress();
  }

  Serial.println("Setup done");
}

void lvgl_think()
{
  lv_timer_handler(); /* let the GUI do its work */  

  static int x = 0;
  x++;
  //lv_obj_set_x(label, x % 480);

  // gfx->flush();
  delay(5);  // помогает сгладить передачу SPI
}