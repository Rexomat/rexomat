#include "rex.h"
#if (USE_LVGL)
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/i2c_master.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "esp_ldo_regulator.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
//#include "esp_lcd_mipi_dsi.h"
#include "esp_cache.h"
#include "esp_heap_caps.h"
#include "esp_private/esp_cache_private.h"
#if (USE_ST7701)
#include "touch/esp_lcd_touch_gt911.h"
#include "lcd/esp_lcd_st7701.h"
#include "lvgl_port_v9_ST7701.h"
#elif (USE_JC8012)
#include "esp_lcd_mipi_dsi.h"
#include "touch/esp_lcd_touch_gsl3680.h"
#include "lcd/esp_lcd_jd9365.h"
#include "lvgl_port_v9_jd9365.h"
#include"pins_config_JC8012.h"
#else
#include "lvgl_mipi/lcd/esp_lcd_jd9165.h"
#include "lvgl_port_v9_JD9165.h"
#endif
#include "demos/lv_demos.h"
#include "driver/ppa.h"
// #include "images/bg240_320.h"


lv_subject_t lvgl_button1;
lv_subject_t lvgl_button2;
lv_subject_t lvgl_button3;
lv_subject_t lvgl_button4;
lv_obj_t *checkbtns[4];
int rex_lvgl_mqtt_aktualisiert=0;

hardcoded_lvgl_buttons rex_lvgl_buttons[REX_LVGL_MQTT_BUTTONS];
/*
void hardcoded_lvgl_buttons::setstate(int num)
{
    state = num;
    if (lvgl_port_lock(-1))
    {
  //  lvgl_button_subject->value.num = num;
      if(num == LV_STATE_CHECKED) lv_obj_add_state(checkbox, LV_STATE_CHECKED);
      else lv_obj_clear_state(checkbox, LV_STATE_CHECKED);
      lvgl_port_unlock();
    }
  //  lvgl_button_subject->notify_restart_query = 0;
}
*/

static void chkbox_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *obj = lv_event_get_target_obj(e);
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        LV_UNUSED(obj);
        const char *txt = lv_checkbox_get_text(obj);
        const char *state = lv_obj_get_state(obj) & LV_STATE_CHECKED ? "Checked" : "Unchecked";
        RexPrintf((char *) "\r\n Text : %s  State : %s\r\n", txt, state);
        LV_UNUSED(txt);
        LV_UNUSED(state);
        LV_LOG_USER("%s: %s", txt, state);
    }
}

void rex_lvgl_button_handler()
{

    int x;
    for (int y = 0; y < REX_LVGL_MQTT_BUTTONS; y++)
    {
        if (rex_lvgl_buttons[y].getstate() != REX_HC_STATE_UNDEFINED)
        {
            x = rex_lvgl_buttons[y].read_num_ifchanged_andset();
            if (x == LV_STATE_CHECKED)
            {
                RexPrintf((char *) "Button %d checked ", y);
                // if(rex_lvgl_buttons[y].getstate())
                if(!rex_lvgl_mqtt_aktualisiert) mqtt_publish(rex_lvgl_buttons[y].target(), "ON");
                rex_lvgl_buttons[y].setstate(rex_lvgl_buttons[y].num());
                if (lvgl_port_lock(-1))
                {
                    lv_obj_add_state(rex_lvgl_buttons[y].checkbox_obj(), LV_STATE_CHECKED);
                    lvgl_port_unlock();
                }
            }
            else if (x == 0)
            {
                RexPrintf((char *) "Button %d unchecked ", y);
                // if(rex_lvgl_buttons[y].getstate())
                if(!rex_lvgl_mqtt_aktualisiert) mqtt_publish(rex_lvgl_buttons[y].target(), "OFF");
                rex_lvgl_buttons[y].setstate(rex_lvgl_buttons[y].num());
                if (lvgl_port_lock(-1))
                {
                    lv_obj_remove_state(rex_lvgl_buttons[y].checkbox_obj(), LV_STATE_CHECKED);
                    lvgl_port_unlock();
                }
            }
        }
    }
}

#define CB_X 600
#define CB_Y 20
#define CB_ABSTAND 45
/**
 * Draw a rectangle to the canvas
 */

void rex_lvgl_rect(int x, int y, int w, int h,lv_palette_t bgcolor,lv_palette_t bordercolor)
{

    // 1. Create a basic object
    lv_obj_t *rect_obj = lv_obj_create(lv_screen_active());

    // 2. Set size and position (or use align)
    lv_obj_set_size(rect_obj, w, h);
    lv_obj_align(rect_obj, LV_ALIGN_TOP_LEFT, x, y); // Or use lv_obj_set_pos

    // 3. Set styles to make it look like a rectangle
    // Main color (fill color)
    lv_obj_set_style_bg_color(rect_obj, lv_palette_main(bgcolor), 0);

    // Optional: Border (outline)
    lv_obj_set_style_border_width(rect_obj, 2, 0);
    lv_obj_set_style_border_color(rect_obj, lv_palette_darken(bordercolor, 1), 0);

    // Optional: Rounded corners
    lv_obj_set_style_radius(rect_obj, 10, 0); // 0 means all corners, can specify corner
}

void rex_lvgl_rect(int x, int y, int w, int h)
{
    rex_lvgl_rect(x,  y,  w, h,LV_PALETTE_TEAL,LV_PALETTE_BLUE);
}

lv_obj_t * play_label;
static void btn_event_play(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * btn = lv_event_get_target_obj(e);
    if(code == LV_EVENT_CLICKED)
    {
        audio_pauseplay(); 
        if(audio_isrunning()) { lv_label_set_text(play_label, LV_SYMBOL_PLAY); }
        else lv_label_set_text(play_label, LV_SYMBOL_PAUSE); // Add the symbol
    }
}
static void btn_event_stop(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * btn = lv_event_get_target_obj(e);
    if(code == LV_EVENT_CLICKED) audio_stop(); 
}
static void btn_event_nextsong(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * btn = lv_event_get_target_obj(e);
    if(code == LV_EVENT_CLICKED) 
    {
        if (audio_input_mode == AUDIO_SDCARD) audio_next_song_from_sd();
        else if (audio_input_mode == AUDIO_WEBRADIO) audio_next_audio_web_radio();
    };
}
static void btn_event_switch_Source(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * btn = lv_event_get_target_obj(e);
    if(code == LV_EVENT_CLICKED) 
    {
        audio_switch_source();
    }
}

static lv_obj_t * vollabel_pa,*vollabel_dev, *brightness_label;

static void slider_event_volume_PA(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target_obj(e);
    int value = lv_slider_get_value(slider);
    audio_PA_setvolume(value);
    lv_label_set_text_fmt(vollabel_pa, "%" LV_PRId32, value);
    lv_obj_align_to(vollabel_pa, slider, LV_ALIGN_OUT_TOP_MID, 0, -15);    /*Align top of the slider*/
}
static void slider_event_volume_DEV(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target_obj(e);
    int value = lv_slider_get_value(slider);
    audio_DEV_setvolume(value);
    lv_label_set_text_fmt(vollabel_dev, "%" LV_PRId32, value);
    lv_obj_align_to(vollabel_dev, slider, LV_ALIGN_OUT_TOP_MID, 0, -15);    /*Align top of the slider*/
}
static void slider_event_brightness(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target_obj(e);
    int value = lv_slider_get_value(slider);
    lvgl_set_brightness(value);
    lv_label_set_text_fmt(brightness_label, "%" LV_PRId32, value);
    lv_obj_align_to(brightness_label, slider, LV_ALIGN_OUT_TOP_MID, 0, -15);    /*Align top of the slider*/
}


#if LV_USE_DRAW_SW_COMPLEX_GRADIENTS

/**
 * Simulate metallic knob using conical gradient
 * For best effect set LV_GRADIENT_MAX_STOPS to 8 or at least 3
 */
void lv_example_style_16(void)
{
#if LV_GRADIENT_MAX_STOPS >= 8
    static const lv_color_t grad_colors[8] = {
        LV_COLOR_MAKE(0xe8, 0xe8, 0xe8),
        LV_COLOR_MAKE(0xff, 0xff, 0xff),
        LV_COLOR_MAKE(0xfa, 0xfa, 0xfa),
        LV_COLOR_MAKE(0x79, 0x79, 0x79),
        LV_COLOR_MAKE(0x48, 0x48, 0x48),
        LV_COLOR_MAKE(0x4b, 0x4b, 0x4b),
        LV_COLOR_MAKE(0x70, 0x70, 0x70),
        LV_COLOR_MAKE(0xe8, 0xe8, 0xe8),
    };
#elif LV_GRADIENT_MAX_STOPS >= 3
    static const lv_color_t grad_colors[3] = {
        LV_COLOR_MAKE(0xe8, 0xe8, 0xe8),
        LV_COLOR_MAKE(0xff, 0xff, 0xff),
        LV_COLOR_MAKE(0x79, 0x79, 0x79),
    };
#else
    static const lv_color_t grad_colors[2] = {
        LV_COLOR_MAKE(0xe8, 0xe8, 0xe8),
        LV_COLOR_MAKE(0x79, 0x79, 0x79),
    };
#endif

    /*Create a style with gradient background and shadow*/
    static lv_style_t style;
    lv_style_init(&style);
    lv_style_set_radius(&style, 100);
    lv_style_set_bg_opa(&style, LV_OPA_COVER);
    lv_style_set_shadow_color(&style, lv_color_black());
    lv_style_set_shadow_width(&style, 20);
    lv_style_set_shadow_offset_x(&style, 20);
    lv_style_set_shadow_offset_y(&style, 20);
    lv_style_set_shadow_opa(&style, LV_OPA_50);
    //lv_grad_conical_ini
    /*First define a color gradient. In this example we use a gray color map with random values.*/
    static lv_grad_dsc_t grad;

    lv_gradient_init_stops(&grad, grad_colors, NULL, NULL, sizeof(grad_colors) / sizeof(lv_color_t));
    /*Make a conical gradient with the center in the middle of the object*/
#if LV_GRADIENT_MAX_STOPS >= 8
    lv_grad_conical_init(&grad, LV_GRAD_CENTER, LV_GRAD_CENTER, 0, 120, LV_GRAD_EXTEND_REFLECT);
#elif LV_GRADIENT_MAX_STOPS >= 3
    lv_grad_conical_init(&grad, LV_GRAD_CENTER, LV_GRAD_CENTER, 45, 125, LV_GRAD_EXTEND_REFLECT);
#else
    lv_grad_conical_init(&grad, LV_GRAD_CENTER, LV_GRAD_CENTER, 45, 110, LV_GRAD_EXTEND_REFLECT);
#endif

    /*Set gradient as background*/
    lv_style_set_bg_grad(&style, &grad);

    /*Create an object with the new style*/
    lv_obj_t * obj = lv_obj_create(lv_screen_active());
    lv_obj_add_style(obj, &style, 0);
    lv_obj_set_size(obj, 100, 100);
    lv_obj_center(obj);
}


#endif /*LV_USE_DRAW_SW_COMPLEX_GRADIENTS*/


/**
 * Create a button with a label and react on click event.
 */
#define MMP_B_Y TFT_WIDTH -80
void rex_mmp_buttons()
{
    rex_lvgl_rect(620,MMP_B_Y-5,TFT_WIDTH-740,60,LV_PALETTE_GREY,LV_PALETTE_BLUE);
    lv_obj_t * btn = lv_button_create(lv_screen_active());     /*Add a button the current screen*/
    lv_obj_set_pos(btn, 630, MMP_B_Y);                            /*Set its position*/
    lv_obj_set_size(btn, 100, 50);                          /*Set its size*/
    lv_obj_add_event_cb(btn, btn_event_play, LV_EVENT_ALL, NULL);           /*Assign a callback to the button*/
    lv_obj_t * label;
    play_label = lv_label_create(btn);          /*Add a label to the button*/
    lv_label_set_text(play_label, LV_SYMBOL_PLAY); // Add the symbol
    lv_obj_center(play_label);


    btn = lv_button_create(lv_screen_active());     /*Add a button the current screen*/
    lv_obj_set_pos(btn, 750, MMP_B_Y);                            /*Set its position*/
    lv_obj_set_size(btn, 100, 50);                          /*Set its size*/
    lv_obj_add_event_cb(btn, btn_event_stop, LV_EVENT_ALL, NULL);           /*Assign a callback to the button*/
    label = lv_label_create(btn);          /*Add a label to the button*/
    lv_label_set_text(label, LV_SYMBOL_STOP); // Add the symbol
    lv_obj_center(label);

    btn = lv_button_create(lv_screen_active());     /*Add a button the current screen*/
    lv_obj_set_pos(btn, 870, MMP_B_Y);                            /*Set its position*/
    lv_obj_set_size(btn, 100, 50);                          /*Set its size*/
    lv_obj_add_event_cb(btn, btn_event_nextsong, LV_EVENT_ALL, NULL);           /*Assign a callback to the button*/
    label = lv_label_create(btn);          /*Add a label to the button*/
    lv_label_set_text(label, LV_SYMBOL_NEXT); // Add the symbol
    lv_obj_center(label);

    btn = lv_button_create(lv_screen_active());     /*Add a button the current screen*/
    lv_obj_set_pos(btn, 990, MMP_B_Y);                            /*Set its position*/
    lv_obj_set_size(btn, 150, 50);                          /*Set its size*/
    lv_obj_add_event_cb(btn, btn_event_switch_Source, LV_EVENT_ALL, NULL);           /*Assign a callback to the button*/
    label = lv_label_create(btn);          /*Add a label to the button*/
    lv_label_set_text(label, "SOURCE"); // Add the symbol
    lv_obj_center(label);
    
    lv_obj_t * slider = lv_slider_create(lv_screen_active());
    lv_slider_set_range(slider, 0, 21);
    lv_obj_set_width(slider, 15);                        
    lv_obj_set_height(slider, 350);     
    lv_slider_set_value(slider,volume,LV_ANIM_ON);                     
    lv_obj_set_pos(slider, TFT_WIDTH -100, 420); 
    //lv_obj_center(slider);                                  
    lv_obj_add_event_cb(slider, slider_event_volume_PA, LV_EVENT_VALUE_CHANGED, NULL);     

    vollabel_pa = lv_label_create(lv_screen_active());
    lv_label_set_text_fmt(vollabel_pa, "%" LV_PRId32, volume);
    //lv_label_set_text(vollabel_pa, ltext); 
    lv_obj_align_to(vollabel_pa, slider, LV_ALIGN_OUT_TOP_MID, 0, -15);    

    slider = lv_slider_create(lv_screen_active());
    lv_slider_set_range(slider, 0, 100);
    lv_obj_set_width(slider, 15);                        
    lv_obj_set_height(slider, 350);     
    lv_slider_set_value(slider,es_volume,LV_ANIM_ON);                     
    lv_obj_set_pos(slider, TFT_WIDTH -60, 420); 
    //lv_obj_center(slider);                                  
    lv_obj_add_event_cb(slider, slider_event_volume_DEV, LV_EVENT_VALUE_CHANGED, NULL);     

    vollabel_dev = lv_label_create(lv_screen_active());
    lv_label_set_text_fmt(vollabel_dev, "%" LV_PRId32, es_volume);
    //lv_label_set_text(vollabel_pa, ltext); 
    lv_obj_align_to(vollabel_dev, slider, LV_ALIGN_OUT_TOP_MID, 0, -15);    
    rex_lvgl_display_banner("Volume",TFT_WIDTH-120,TFT_HEIGHT-25,100,20,LV_PALETTE_GREY,LV_PALETTE_NONE);    

}

#define MMP_X   600
#define MMP_Y   650
void rex_mediaplayer()
{
    rex_lvgl_rect(MMP_X,MMP_Y,TFT_WIDTH-720,150,LV_PALETTE_BLUE_GREY,LV_PALETTE_GREEN);
    int xstart=MMP_X,ystart=MMP_Y;

    rex_mmp_buttons();
    //lv_example_style_16();
    

}

void rex_lvgl_schalter(void)
{
    // lv_obj_set_flex_flow(lv_screen_active(), LV_FLEX_FLOW_COLUMN);
    // lv_obj_set_flex_align(lv_screen_active(), LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER);
    // lv_obj_t *rahmen=lv_draw_rect(lv_screen_active());
    rex_lvgl_rect(CB_X - 20, CB_Y - 10, 190, 200);

    int y = CB_Y;
    lv_obj_t *cb;
    cb = lv_checkbox_create(lv_screen_active());
    lv_obj_set_style_text_font(cb, &lv_font_montserrat_32, 0);
    // lv_obj_set_size(200);
    lv_obj_set_x(cb, CB_X);
    lv_obj_set_y(cb, y);
    y += CB_ABSTAND;
    lv_checkbox_set_text(cb, "Emil");
    lv_obj_add_event_cb(cb, chkbox_event_handler, LV_EVENT_ALL, NULL);
    lv_subject_init_int(&lvgl_button1, 0);
    lv_obj_bind_checked(cb, &lvgl_button1);
    checkbtns[0] = cb;
    cb = lv_checkbox_create(lv_screen_active());
    lv_obj_set_x(cb, CB_X);
    lv_obj_set_y(cb, y);
    y += CB_ABSTAND;
    lv_obj_set_style_text_font(cb, &lv_font_montserrat_32, 0);
    lv_checkbox_set_text(cb, "Hugo");
    // lv_obj_add_state(cb, LV_STATE_CHECKED);
    lv_obj_add_event_cb(cb, chkbox_event_handler, LV_EVENT_ALL, NULL);
    lv_subject_init_int(&lvgl_button2, 0);
    lv_obj_bind_checked(cb, &lvgl_button2);
    checkbtns[1] = cb;
    cb = lv_checkbox_create(lv_screen_active());
    lv_obj_set_x(cb, CB_X);
    lv_obj_set_y(cb, y);
    y += CB_ABSTAND;
    lv_obj_set_style_text_font(cb, &lv_font_montserrat_32, 0);
    lv_checkbox_set_text(cb, "Gabi");
    // lv_obj_add_state(cb, LV_STATE_DISABLED);
    lv_obj_add_event_cb(cb, chkbox_event_handler, LV_EVENT_ALL, NULL);
    lv_subject_init_int(&lvgl_button3, 0);
    lv_obj_bind_checked(cb, &lvgl_button3);
    checkbtns[2] = cb;
    cb = lv_checkbox_create(lv_screen_active());
    lv_obj_set_x(cb, CB_X);
    lv_obj_set_y(cb, y);
    y += CB_ABSTAND;
    lv_obj_set_style_text_font(cb, &lv_font_montserrat_32, 0);
    // lv_obj_add_state(cb, LV_STATE_CHECKED | LV_STATE_DISABLED);
    lv_checkbox_set_text(cb, "Sesam");
    lv_obj_add_event_cb(cb, chkbox_event_handler, LV_EVENT_ALL, NULL);
    lv_subject_init_int(&lvgl_button4, 0);
    lv_obj_bind_checked(cb, &lvgl_button4);
    checkbtns[3] = cb;
    lv_obj_update_layout(cb);
}

#if tretrt && LV_BUILD_EXAMPLES

/**
 * A round scale with section and custom styling
 */
void lv_example_scale_4(void)
{
    lv_obj_t *scale = lv_scale_create(lv_screen_active());
    lv_obj_set_size(scale, 150, 150);
    lv_scale_set_label_show(scale, true);
    lv_scale_set_mode(scale, LV_SCALE_MODE_ROUND_OUTER);
    lv_obj_center(scale);

    lv_scale_set_total_tick_count(scale, 21);
    lv_scale_set_major_tick_every(scale, 5);

    lv_obj_set_style_length(scale, 5, LV_PART_ITEMS);
    lv_obj_set_style_length(scale, 10, LV_PART_INDICATOR);
    lv_scale_set_range(scale, 0, 100);

    static const char *custom_labels[] = {"0 °C", "25 °C", "50 °C", "75 °C", "100 °C", NULL};
    lv_scale_set_text_src(scale, custom_labels);

    static lv_style_t indicator_style;
    lv_style_init(&indicator_style);

    /* Label style properties */
    lv_style_set_text_font(&indicator_style, LV_FONT_DEFAULT);
    lv_style_set_text_color(&indicator_style, lv_palette_darken(LV_PALETTE_BLUE, 3));

    /* Major tick properties */
    lv_style_set_line_color(&indicator_style, lv_palette_darken(LV_PALETTE_BLUE, 3));
    lv_style_set_width(&indicator_style, 10U);     /*Tick length*/
    lv_style_set_line_width(&indicator_style, 2U); /*Tick width*/
    lv_obj_add_style(scale, &indicator_style, LV_PART_INDICATOR);

    static lv_style_t minor_ticks_style;
    lv_style_init(&minor_ticks_style);
    lv_style_set_line_color(&minor_ticks_style, lv_palette_lighten(LV_PALETTE_BLUE, 2));
    lv_style_set_width(&minor_ticks_style, 5U);      /*Tick length*/
    lv_style_set_line_width(&minor_ticks_style, 2U); /*Tick width*/
    lv_obj_add_style(scale, &minor_ticks_style, LV_PART_ITEMS);

    static lv_style_t main_line_style;
    lv_style_init(&main_line_style);
    /* Main line properties */
    lv_style_set_arc_color(&main_line_style, lv_palette_darken(LV_PALETTE_BLUE, 3));
    lv_style_set_arc_width(&main_line_style, 2U); /*Tick width*/
    lv_obj_add_style(scale, &main_line_style, LV_PART_MAIN);

    /* Add a section */
    static lv_style_t section_minor_tick_style;
    static lv_style_t section_label_style;
    static lv_style_t section_main_line_style;

    lv_style_init(&section_label_style);
    lv_style_init(&section_minor_tick_style);
    lv_style_init(&section_main_line_style);

    /* Label style properties */
    lv_style_set_text_font(&section_label_style, LV_FONT_DEFAULT);
    lv_style_set_text_color(&section_label_style, lv_palette_darken(LV_PALETTE_RED, 3));

    lv_style_set_line_color(&section_label_style, lv_palette_darken(LV_PALETTE_RED, 3));
    lv_style_set_line_width(&section_label_style, 5U); /*Tick width*/

    lv_style_set_line_color(&section_minor_tick_style, lv_palette_lighten(LV_PALETTE_RED, 2));
    lv_style_set_line_width(&section_minor_tick_style, 4U); /*Tick width*/

    /* Main line properties */
    lv_style_set_arc_color(&section_main_line_style, lv_palette_darken(LV_PALETTE_RED, 3));
    lv_style_set_arc_width(&section_main_line_style, 4U); /*Tick width*/

    /* Configure section styles */
    lv_scale_section_t *section = lv_scale_add_section(scale);
    lv_scale_set_section_range(scale, section, 75, 100);
    lv_scale_set_section_style_indicator(scale, section, &section_label_style);
    lv_scale_set_section_style_items(scale, section, &section_minor_tick_style);
    lv_scale_set_section_style_main(scale, section, &section_main_line_style);
}

#endif

static void win_event_handler(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target_obj(e);
    LV_UNUSED(obj);
    LV_LOG_USER("Button %d clicked", (int)lv_obj_get_index(obj));
}

static void textarea_event_handler(lv_event_t *e)
{
    lv_obj_t *ta = lv_event_get_target_obj(e);
    //lv_textarea_set_one_line(ta);
    LV_UNUSED(ta);
    LV_LOG_USER("Enter was pressed. The current text is: %s", lv_textarea_get_text(ta));
}

static void ta_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *ta = lv_event_get_target_obj(e);
    lv_obj_t *kb = (lv_obj_t *)lv_event_get_user_data(e);
    if (code == LV_EVENT_FOCUSED)
    {
        lv_keyboard_set_textarea(kb, ta);
        lv_obj_remove_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }

    if (code == LV_EVENT_DEFOCUSED)
    {
        lv_keyboard_set_textarea(kb, NULL);
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }
}

void rex_lvgl_keyboard(int posx,int posy)
{
    /*Create a keyboard to use it with an of the text areas*/
    lv_obj_t *kb = lv_keyboard_create(lv_screen_active());
    lv_obj_set_pos(kb, posx, posy);
    lv_obj_align(kb, LV_ALIGN_TOP_LEFT, 0, 330);
    lv_obj_set_style_bg_color(kb, lv_palette_main(LV_PALETTE_LIGHT_GREEN), 0);
    /*Create a text area. The keyboard will write here*/
    lv_textarea_set_placeholder_text(windowsText_obj, "Hello");
    // lv_obj_set_size(ta1, 140, 80);
    lv_keyboard_set_textarea(kb, windowsText_obj);
}

void rex_lvgl_brightness()
{
      
    lv_obj_t * slider = lv_slider_create(lv_screen_active());
    lv_slider_set_range(slider, 0, 100);
    lv_obj_set_width(slider, 10);                        
    lv_obj_set_height(slider, 250);     
    lv_slider_set_value(slider,tft_brightness,LV_ANIM_ON);                     
    lv_obj_set_pos(slider, TFT_WIDTH -40, 40); 
    //lv_obj_center(slider);                                  
    lv_obj_add_event_cb(slider, slider_event_brightness, LV_EVENT_VALUE_CHANGED, NULL);     

    brightness_label = lv_label_create(lv_screen_active());
    lv_label_set_text_fmt(brightness_label, "%" LV_PRId32, tft_brightness);
    //lv_label_set_text(vollabel_pa, ltext); 
    lv_obj_align_to(brightness_label, slider, LV_ALIGN_OUT_TOP_MID, 0, -15);    

}

void Rex_an_Editor(char *newtext)
{
    if (windowsText_obj)
    {
        if (lvgl_port_lock(-1))
        {
            lv_textarea_add_text(windowsText_obj, newtext);
            lvgl_port_unlock();
        }
    }
}

#define MONITOR_BUFF_LEN    1024

char *rex_monitor_buff=NULL;
int mbuffpos=0;
uint32_t rudi=0;

void Rex_flush_Monitor()
{
    if (Monitor_obj && mbuffpos && rex_monitor_buff)
    {
     if (lvgl_port_lock(-1) )
        {
            lv_textarea_add_text(Monitor_obj, rex_monitor_buff);
            lvgl_port_unlock();
        }
     mbuffpos=0;rex_monitor_buff[0]=0;
    }
   
}

void Rex_an_Monitor(char *newtext)
{
    int slen=strlen(newtext);

    if(rex_monitor_buff == NULL)
    {
        rex_monitor_buff=(char *) heap_caps_malloc(MONITOR_BUFF_LEN+1,MALLOC_CAP_SPIRAM);
        if(rex_monitor_buff == NULL) return;
    }
    if(mbuffpos + slen > MONITOR_BUFF_LEN || (rudi < millis() && mbuffpos)) { Rex_flush_Monitor(); rudi=millis()+1000; }
    if (Monitor_obj )
    {
        strncpy(&rex_monitor_buff[mbuffpos],newtext,slen);
        mbuffpos+=slen;
        rex_monitor_buff[mbuffpos]=0;          
    }
}

lv_obj_t *now_playing=NULL;

void rex_lvgl_nowplaying(char *newtext)
{
        if (lvgl_port_lock(-1) && now_playing != NULL)
        {
            lv_label_set_text(now_playing, newtext);
            lvgl_port_unlock();
        } 
}

/*void rex_lvgl_display_box(char *text ,int posx,int posy, int wid,int hei,lv_palette_t color,lv_palette_t bgcolor)
{
    static lv_style_t style;
    lv_style_init(&style);

    lv_style_set_radius(&style, 5);
    lv_style_set_bg_opa(&style, LV_OPA_COVER);
     lv_style_set_width(&style,wid);
      lv_style_set_height(&style,hei);
      lv_style_set_x(&style,posx);
      lv_style_set_y(&style,posy);
    lv_style_set_bg_color(&style, lv_palette_lighten(LV_PALETTE_GREY, 2));
    lv_style_set_border_width(&style, 2);
    lv_style_set_border_color(&style, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_pad_all(&style, 10);

    lv_style_set_text_color(&style, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_text_letter_space(&style, 3);
    lv_style_set_text_line_space(&style, 20);
    lv_style_set_text_decor(&style, LV_TEXT_DECOR_NONE);

    lv_obj_t * obj = lv_label_create(lv_screen_active());
    lv_obj_add_style(obj, &style, 0);
    lv_label_set_text(obj, text);
    lv_obj_align(obj, LV_ALIGN_DEFAULT,posx, posy);
}
*/

// lv_style_t std_banner_style;

#define BANNER_H 20
/*void rex_set_lvgl_style()
{
    lv_style_init(&std_banner_style);

    lv_style_set_radius(&std_banner_style, 5);
    lv_style_set_bg_opa(&std_banner_style, LV_OPA_COVER);
    lv_style_set_bg_color(&std_banner_style, lv_palette_lighten(LV_PALETTE_AMBER, 2));
    lv_style_set_border_width(&std_banner_style, 2);
    lv_style_set_border_color(&std_banner_style, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_pad_all(&std_banner_style, 10);
    lv_style_set_text_color(&std_banner_style, lv_palette_main(LV_PALETTE_LIGHT_GREEN));
    lv_style_set_text_letter_space(&std_banner_style, 2);
    lv_style_set_text_line_space(&std_banner_style, 2);
    lv_style_set_text_decor(&std_banner_style, LV_TEXT_DECOR_NONE);
    lv_style_set_text_align(&std_banner_style,LV_TEXT_ALIGN_CENTER ); // Position des textes im Feld

}
*/
lv_obj_t *rex_lvgl_display_banner(char *text, int posx, int posy, int wid, int hei, lv_palette_t color, lv_palette_t bgcolor)
{

    lv_style_t *newstyle=new(lv_style_t);
    lv_style_init(newstyle);
    lv_style_set_radius(newstyle, 5);
    lv_style_set_bg_opa(newstyle, LV_OPA_COVER);
    lv_style_set_bg_color(newstyle, lv_palette_lighten(color, 2));
    lv_style_set_border_width(newstyle, 2);
    lv_style_set_border_color(newstyle, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_pad_all(newstyle, 2);
    lv_style_set_text_color(newstyle, lv_palette_main(bgcolor));
    lv_style_set_text_letter_space(newstyle, 2);
    lv_style_set_text_line_space(newstyle, 2);
    lv_style_set_text_decor(newstyle, LV_TEXT_DECOR_NONE);
    lv_style_set_text_align(newstyle, LV_TEXT_ALIGN_CENTER); // Position des textes im Feld
    lv_style_set_width(newstyle, wid);
    lv_style_set_height(newstyle, BANNER_H);
    lv_style_set_x(newstyle, posx);
    lv_style_set_y(newstyle, posy);
    /*Create an object with the new style*/
    lv_obj_t *obj = lv_label_create(lv_screen_active());
    lv_obj_add_style(obj, newstyle, 0);
    lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, 0);
    lv_obj_align(obj, LV_ALIGN_TOP_LEFT, posx, posy); // Position des Feldes auf dem Bildschirm
    lv_label_set_text(obj, text);

    return obj;
}

lv_obj_t *rex_lvgl_display_clock(char *text, int posx, int posy, int wid, int hei, lv_palette_t color, lv_palette_t bgcolor)
{

    static lv_style_t style;
    lv_style_init(&style);

    lv_style_set_radius(&style, 5);
    lv_style_set_bg_opa(&style, LV_OPA_COVER);
    lv_style_set_width(&style, wid);
    lv_style_set_height(&style, hei);
    lv_style_set_x(&style, posx);
    lv_style_set_y(&style, posy);
    lv_style_set_bg_color(&style, lv_palette_lighten(bgcolor, 2));
    lv_style_set_border_width(&style, 2);
    lv_style_set_border_color(&style, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_pad_all(&style, 4);

    lv_style_set_text_color(&style, lv_palette_main(color));
    lv_style_set_text_letter_space(&style, 2);
    lv_style_set_text_line_space(&style, 2);
    lv_style_set_text_decor(&style, LV_TEXT_DECOR_NONE);
    lv_style_set_text_align(&style, LV_TEXT_ALIGN_LEFT); // Position des textes im Feld

    /*Create an object with the new style*/
    lv_obj_t *obj = lv_label_create(lv_screen_active());
    lv_obj_add_style(obj, &style, 0);
    lv_obj_set_style_text_font(obj, &lv_font_montserrat_48, 0);
    lv_obj_align(obj, LV_ALIGN_TOP_LEFT, posx, posy); // Position des Feldes auf dem Bildschirm
    lv_label_set_text(obj, text);

    return obj;
}


lv_obj_t *rex_lvgl_display_box(char *label, char *text, int posx, int posy, int wid, int hei, lv_palette_t tcolor, lv_palette_t bgcolor,lv_palette_t banner_color = LV_PALETTE_GREY, lv_palette_t banner_bgcolor = LV_PALETTE_DEEP_ORANGE)
{
    rex_lvgl_display_banner(label, posx, posy, wid, hei, banner_color, banner_bgcolor);


    lv_style_t *newstyle=new(lv_style_t);

    lv_style_init(newstyle);

    lv_style_set_radius(newstyle, 5);
    lv_style_set_bg_opa(newstyle, LV_OPA_COVER);
    lv_style_set_width(newstyle, wid);
    lv_style_set_height(newstyle, hei - BANNER_H);
    lv_style_set_x(newstyle, posx);
    lv_style_set_y(newstyle, posy + BANNER_H);
    lv_style_set_bg_color(newstyle, lv_palette_lighten(bgcolor, 2));
    lv_style_set_border_width(newstyle, 2);
    lv_style_set_border_color(newstyle, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_pad_all(newstyle, 2);

    lv_style_set_text_color(newstyle, lv_palette_main(tcolor));
    lv_style_set_text_letter_space(newstyle, 2);
    lv_style_set_text_line_space(newstyle, 2);
    lv_style_set_text_decor(newstyle, LV_TEXT_DECOR_NONE);
    lv_style_set_text_align(newstyle, LV_TEXT_ALIGN_CENTER); // Position des textes im Feld

    /*Create an object with the new style*/
    lv_obj_t *obj = lv_label_create(lv_screen_active());
    lv_obj_add_style(obj, newstyle, 0);
    lv_obj_set_style_text_font(obj, &lv_font_montserrat_32, 0);
    lv_obj_align(obj, LV_ALIGN_TOP_LEFT, posx, posy + BANNER_H); // Position des Feldes auf dem Bildschirm
    lv_label_set_text(obj, text);

    return obj;
}

void lv_textconsole(void) /// Eingabefenster mit anscreen Keyboard
{
    rex_lvgl_display_banner("Texteditor", 200, 150, 150, 25, LV_PALETTE_BLUE, LV_PALETTE_LIGHT_GREEN);

    lv_obj_t *tb = lv_textarea_create(lv_screen_active());
    // lv_textarea_set_one_line(ta, true);
    // lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 10);
    lv_obj_align(tb, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_x(tb, 20);
    lv_obj_set_y(tb, 170);
    lv_obj_set_width(tb, 380);
    lv_obj_set_height(tb, 150);
    lv_obj_set_style_bg_color(tb, lv_palette_lighten(LV_PALETTE_ORANGE, 1), 10);
    lv_obj_add_event_cb(tb, textarea_event_handler, LV_EVENT_READY, tb);
    lv_obj_add_state(tb, LV_STATE_FOCUSED); /*To be sure the cursor is visible*/
    windowsText_obj = tb;

    /*Create a keyboard to use it with an of the text areas*/
    lv_obj_t *kb = lv_keyboard_create(lv_screen_active());
    lv_obj_set_pos(kb, 10, 230);
    lv_obj_align(kb, LV_ALIGN_TOP_LEFT, 0, 330);
    lv_obj_set_style_bg_color(kb, lv_palette_main(LV_PALETTE_LIGHT_GREEN), 0);
    /*Create a text area. The keyboard will write here*/
    lv_textarea_set_placeholder_text(windowsText_obj, "Hello");
    // lv_obj_set_size(ta1, 140, 80);
    lv_keyboard_set_textarea(kb, windowsText_obj);
}

void rex_lvgl_monitor()
{
    rex_lvgl_display_banner("Monitor", 800, 380, 100, 25, LV_PALETTE_BLUE, LV_PALETTE_LIGHT_GREEN);
    lv_obj_t *ta = lv_textarea_create(lv_screen_active());
    // lv_textarea_set_one_line(ta, true);
    lv_obj_set_x(ta, 800);
    lv_obj_set_y(ta, 400);
    lv_obj_set_width(ta, 360);
    lv_obj_set_height(ta, 180);
    // lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 10);
    lv_obj_add_event_cb(ta, textarea_event_handler, LV_EVENT_READY, ta);
    // lv_obj_add_state(ta, LV_STATE_FOCUSED); /*To be sure the cursor is visible*/
    lv_textarea_add_text(ta, "Nussa abber am staunen");
    Monitor_obj = ta;
}
#define CANVAS_WIDTH 50
#define CANVAS_HEIGHT 50

lv_obj_t *jpgimg;

#if (HAS_SD)
uint8_t *read_image_from_sd(const char *filename)
{
//      File ImageFile = LittleFS.open(filename);
        File ImageFile = SD_DUMMY.open(filename);
        if (ImageFile)
      {
            RexPrintf((char *) "File : Success: %s \n", filename);
      }
      else
      {
            // Datei nicht gefunden, Fehlermeldung anzeigen
            Serial.printf("File : Error: %s", filename);
            lv_obj_t *label = lv_label_create(lv_scr_act());
            lv_label_set_text(label, "File : Error");
            lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
            lv_label_set_text(label, filename);
            lv_obj_align(label, LV_ALIGN_CENTER, 20, 0);
      }
      if (!ImageFile)
      {
            RexPrintfln((char *) "Error opening file");
            return NULL;
      }
      uint32_t fileSize = ImageFile.size();
      RexPrintf((char *) "\r\n Dateigröße %d ", fileSize);
      uint8_t *buffer = (uint8_t *)malloc(fileSize);
      if (!buffer)
      {
            RexPrintfln((char *) "Memory allocation failed");
            ImageFile.close();
            return NULL;
      }
      uint32_t bytesRead = 0;
      while (bytesRead < fileSize)
            bytesRead += ImageFile.read(buffer + bytesRead, fileSize - bytesRead);
      ImageFile.close();
      return buffer;
}

void load_image_from_sd(const char *filename, int x, int y)
{

      uint8_t *image_data = read_image_from_sd(filename);

      if (image_data)
      {

            //  lv_lock();
            lv_img_dsc_t img_dsc;
            img_dsc.data = image_data;
            // img_dsc.header. = 0;
            img_dsc.header.w = 304;                     // Replace with actual image width
            img_dsc.header.h = 300;                     // Replace with actual image height
            img_dsc.header.cf = LV_COLOR_FORMAT_RGB565; // Adjust color format as needed

            jpgimg = lv_img_create(lv_screen_active());
            lv_obj_align(jpgimg, LV_ALIGN_OUT_TOP_LEFT, x, y);
            lv_img_set_src(jpgimg, &img_dsc);
            lv_obj_center(jpgimg);
            // lv_obj_is_visible(jpgimg);
            //  free(image_data);
            // lv_timer
            // lv_image_buf_free(img_dsc)
            // lv_unlock();
            RexPrintf((char *) "JPG ENDE");
            //lv_timer_handler();
            RexPrintf((char *) "JPG ganz ENDE");
      }
}

#endif

int akt_cam=0;

void tft_diashow() // jede Sekunde aufrufen oder anderen Zähler verwenden
{
  static int osi, fmode = 255;
#if BUILD_SYS == SYS_TTGO_TDISPLAY
  if (sleepmode == 2)
  {
    tft.startWrite();
    tft.sleep();
    tft.setBrightness(0);
    tft.endWrite();
    return;
  }
  else
    return;
#endif

    if (fmode != filemode)
    {
        load_filelist();
        osi = 0;
        fmode = filemode;
    }

    if (osi >= 30 && filelist.filecnt != 0 && (sleepmode || bitRead64(station_config, CONFIG_HAS_TOUCH)))
    {
#if (USE_LVGL)
      int x;
      if(filelist.filecnt > JBUFFERSIZE) x= random(0, JBUFFERSIZE);
      else x = random(0, filelist.filecnt);
#else
      int x = random(0, filelist.filecnt);
#endif
      char filename[120],myuri[64];
      uint32_t tim1;
      switch (filemode)
      {
      case 0:
        //sprintf(filename, "http://%s%s%s", html_pic_url, URL_SUB_PATH, filelist.files[x]->filename);
        //        RexPrintf((char *) "\nState %d millis %d",statusi,millis());
        //RexPrintf((char *) "\nTry to download %s%s", html_pic_url, myuri);
#if(USE_LVGL)
        sprintf(myuri, "%s%s",URL_SUB_PATH, filelist.files[x]->filename);
        //ESP_LOGI(TAG, "[APP] Free memory: %" PRIu32 " bytes", esp_get_free_heap_size());
        tim1=millis();   
#if (DONT_USE_SPIRAMBUFFER4JPG)          
        RexPrintf((char *) "\nTry to download %s%s", html_pic_url, myuri);   
        if(get_http_file(html_pic_url,myuri)) lv_diashow();
#else

        RexPrintf((char *) "\nUse Images From Cam %d in RAm", akt_cam+1);


        if(akt_cam && strcmp("0.0.0.0",cam2_ip.toString().c_str())) {  http_CAMStream((char *) cam2_ip.toString().c_str()); akt_cam=0; RexPrintf((char *) "from IP: %s\r\n", cam2_ip.toString()); }
        else { http_CAMStream((char *) cam1_ip.toString().c_str()); akt_cam=1; RexPrintf((char *) "from IP: %s\r\n", cam1_ip.toString());}
        //lv_diashow(x); 
#endif
        RexPrintf("\rTime fpr JPG from SPIRAM %d HEAP: %d\r\n",millis()-tim1,esp_get_free_heap_size());        

#else
        if(strstr(filename,".jpg")) tft.drawJpgUrl(filename); // Check , important  Use Lovyan Version 1.18 or lower
#endif        
        break;

      case 1:
        sprintf(filename, "/%s", filelist.files[x]->filename);
        //        RexPrintf((char *) "\nState %d millis %d",statusi,millis());
        RexPrintf((char *) "\nTry to LOAD from SD %s", filename);
        //if (strstr(filename, ".jpg")) tft.drawJpgFile(SD, filename);
        break;

      case 2:
        sprintf(filename, "/%s", filelist.files[x]->filename);
        //        RexPrintf((char *) "\nState %d millis %d",statusi,millis());
        RexPrintf((char *) "\nTry to load from LittleFS %s", filename);
        //if (strstr(filename, ".jpg")) tft.drawJpgFile(LittleFS, filename);
        break;

      default:
        break;
      }
      redraw_watch = 1;
      osi = 0;
    }
    else osi++;

}

//static void rex_lv_image_set_src(lv_obj_t * obj, const void * src);

void rex_lvgl_mainapp()
{

    if (lvgl_port_lock(-1))
    {

       // lv_example_tjpgd_1();
       // delay(5000);                        
        innen_temp_obj = rex_lvgl_display_box("Innen", "Test ", 10, 20, 180, 55, LV_PALETTE_NONE, LV_PALETTE_DEEP_PURPLE,LV_PALETTE_TEAL,LV_PALETTE_NONE);
 #if (USE_JC8012)              
        extern_temp_obj = rex_lvgl_display_box("Aussen", "Test", 10, 90, 180, 55, LV_PALETTE_DEEP_PURPLE, LV_PALETTE_DEEP_ORANGE,LV_PALETTE_GREY,LV_PALETTE_INDIGO);
        variotemp_obj[0] = rex_lvgl_display_box("Achim", "Test", 10, 230, 180, 55, LV_PALETTE_DEEP_PURPLE, LV_PALETTE_DEEP_ORANGE,LV_PALETTE_GREY,LV_PALETTE_INDIGO);
        variotemp_obj[1] = rex_lvgl_display_box("Temp Garten", "Test", 10, 160, 180, 55, LV_PALETTE_DEEP_PURPLE, LV_PALETTE_DEEP_ORANGE,LV_PALETTE_GREY,LV_PALETTE_INDIGO);
        variotemp_obj[2] = rex_lvgl_display_box("Luftfeuchte", "Test", 180, 90, 180, 55, LV_PALETTE_DEEP_PURPLE, LV_PALETTE_DEEP_ORANGE,LV_PALETTE_GREY,LV_PALETTE_INDIGO);
        variotemp_obj[3] = rex_lvgl_display_box("Staub Garten", "Test ", 180, 230, 180, 55, LV_PALETTE_DEEP_PURPLE, LV_PALETTE_DEEP_ORANGE,LV_PALETTE_GREY,LV_PALETTE_INDIGO);
        variotemp_obj[4] = rex_lvgl_display_box("CO2 / ppm", "Test ", 180, 160, 180, 55, LV_PALETTE_DEEP_PURPLE, LV_PALETTE_DEEP_ORANGE,LV_PALETTE_GREY,LV_PALETTE_INDIGO);
        memory_obj = rex_lvgl_display_box("Mem free", "Test ", 350, 160, 180, 55, LV_PALETTE_DEEP_PURPLE, LV_PALETTE_DEEP_ORANGE,LV_PALETTE_GREY,LV_PALETTE_INDIGO);
        psram_obj = rex_lvgl_display_box("PSRAM free", "Test ", 350, 90, 180, 55, LV_PALETTE_DEEP_PURPLE, LV_PALETTE_DEEP_ORANGE,LV_PALETTE_GREY,LV_PALETTE_INDIGO);
        clock_obj = rex_lvgl_display_clock("CLOCK ", 300, 15, 236, 70, LV_PALETTE_LIME, LV_PALETTE_DEEP_PURPLE);
        // lv_rect();
        rex_lvgl_schalter();
        rex_lvgl_buttons[0].begin(checkbtns[0], &lvgl_button1, "REXAPPS/remote/Wohnzimmer/tasmota_B44D1B/POWER1", "REXAPPS/remote/Wohnzimmer/tasmota_B44D1B/cmnd/tasmota/POWER1");
        rex_lvgl_buttons[1].begin(checkbtns[1], &lvgl_button2, "REXAPPS/remote/Wohnzimmer/tasmota_B44D1B/POWER2", "REXAPPS/remote/Wohnzimmer/tasmota_B44D1B/cmnd/tasmota/POWER2");

        // lv_textconsole();
        rex_lvgl_monitor();
        rex_lvgl_brightness();
        rex_lvgl_read_charts_data(STDCHARTS);
        rex_lvgl_init_charts();
        rex_lvgl_check_charts();
        rex_lvgl_temp_chart();
        rex_lvgl_temp_chart_out();
        rex_mediaplayer();
        now_playing= rex_lvgl_display_box("Now playing", "Test ", 650, 650, 500, 60, LV_PALETTE_BLUE, LV_PALETTE_GREY,LV_PALETTE_AMBER,LV_PALETTE_INDIGO);
#else
        clock_obj = rex_lvgl_display_clock("CLOCK ", 10, 15, 236, 70, LV_PALETTE_LIME, LV_PALETTE_DEEP_PURPLE);
#endif
        //lv_example_win();
//        lv_malloc
        //lv_example_tjpgd_12();
 //       lv_example_buttonmatrix_2();
        //

        //load_image_from_sd("/test.jpg", 620,40);
        lvgl_port_unlock();
       // delay(4000);
       
    }
}
#endif