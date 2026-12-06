//#pragma GCC push_options
//#pragma GCC optimize("O3")

#include "rex.h"


#if (USE_LVGL)

#if (USE_LVGL)
#include <Arduino.h>
#include "lvgl.h"
#include "demos/lv_demos.h"
#if (USE_JD9165)
#include "pins_config_JD9165.h"
#include "lvgl_port_v9_JD9165.h"
#elif (USE_JC8012)
#include "pins_config_JC8012.h"
#include "lvgl_port_v9_jd9365.h"
#else
#include "pins_config_JC4880.h"
#include "lvgl_port_v9_ST7701.h"
#endif
#else
#include <Arduino_GFX_Library.h>
Arduino_DataBus *bus = new Arduino_ESP32DSIPanel(16 /* DC */, 5 /* CS */);
Arduino_GFX *gfx = new Arduino_(bus, 17 /* RST */);
#endif

lv_obj_t *chart_temp1=NULL,*chart_temp2=NULL;
lv_chart_series_t *temp_serie_in,*temp_serie_out;
lv_chart_series_t *temp_serie_prev_in,*temp_serie_prev_out;
lv_chart_series_t *temp_serie_act_in,*temp_serie_act_out;

lv_obj_t *extern_temp_obj = NULL, *innen_temp_obj = NULL, *clock_obj = NULL;
lv_obj_t *Monitor_obj = NULL, *windowsText_obj = NULL, *variotemp_obj[MAXVARIOTEMPS];
lv_obj_t *checkbox_obj = NULL, *memory_obj,*psram_obj;

/**
 * A very basic line chart
 */
#if LV_USE_CHART && LV_BUILD_EXAMPLES
#define TEMPCHART1_COLUMNS    (24 * 4)          // 1/4 h steps
#define TEMPCHART1_LENGTH     420
#define TEMPCHART1_POSX       800

lv_obj_t *temp1_vscale,*temp1_hscale;
lv_obj_t *temp2_vscale,*temp2_hscale;


int32_t rex_chart_array_temp1[TEMPCHART1_COLUMNS], rex_chart_array_temp2[TEMPCHART1_COLUMNS];
int32_t rca_temp1_min=17,rca_temp1_max=18;
int32_t rca_temp2_min=5,rca_temp2_max=10;



void rex_lvgl_read_charts_data(char *filename)
{
      int32_t h=rex_chart_array_temp1[0],t=h;
      File configFile = LittleFS.open(filename, "r");

      if (!configFile)
      {
            if (logmodus)
                  RexPrintfln((char *) "Failed to open %s for writing",filename);
            return;
      }
      char dumsel[8];
      for(int x=0; x < TEMPCHART1_COLUMNS; x++)
      {
            configFile.readBytesUntil(';',dumsel,7);
            rex_chart_array_temp1[x]=atoi(dumsel);  
      }
      
      for(int x=0; x < TEMPCHART1_COLUMNS; x++)
      {
            configFile.readBytesUntil(';',dumsel,7);
            rex_chart_array_temp2[x]=atoi(dumsel);  
      }
      configFile.close();
}

void rex_lvgl_write_charts_data(char *filename)
{
      File configFile = LittleFS.open(filename, "w");
      if (!configFile)
      {
            if (logmodus)
                  RexPrintfln((char *) "Failed to open %s for writing",filename);
            return;
      }
      for(int x=0; x < TEMPCHART1_COLUMNS; x++)
      {
            configFile.printf("%d;",rex_chart_array_temp1[x]);
      }
      for(int x=0; x < TEMPCHART1_COLUMNS; x++)
      {
            configFile.printf("%d;",rex_chart_array_temp2[x]);
      }
      configFile.close();
}

void rex_lvgl_write_daily_data()
{
char dumsel[20];
      sprintf(dumsel,"/data/%.2d%.2d%d.dta",days(),months(),years());
      rex_lvgl_write_charts_data(dumsel);
}

void rex_lvgl_check_charts()
{
      int32_t h=20,t=17;
 //     rex_lvgl_write_charts_data(STDCHARTS);

      for(int x=0; x < TEMPCHART1_COLUMNS ; x++)
      {
            if(rex_chart_array_temp1[x] != 0xfff)
            {
                  if(rex_chart_array_temp1[x] < t) t=rex_chart_array_temp1[x];
                  else if(rex_chart_array_temp1[x] > h) h=rex_chart_array_temp1[x];      
            }
      }
      rca_temp1_min=t; rca_temp1_max=h;

      h=10,t=5;
      for(int x=0; x < TEMPCHART1_COLUMNS ; x++)
      {
            if(rex_chart_array_temp2[x] != 0xfff)
            {            
                  if(rex_chart_array_temp2[x] < t) t=rex_chart_array_temp2[x];
                  else if(rex_chart_array_temp2[x] > h) h=rex_chart_array_temp2[x];     
            }       
      }
      rca_temp2_min=t; rca_temp2_max=h;
      
}

void rex_lvgl_init_charts()
{
      for(int x=0; x < TEMPCHART1_COLUMNS ; x++)
      {
            rex_chart_array_temp1[x]=0xfff;
            rex_chart_array_temp2[x]=0xfff;
      }
}



void rex_lvgl_switch_series()
{
      if (lvgl_port_lock(-1))
      {
            if(temp_serie_act_in == temp_serie_in)
            {
                  lv_chart_set_series_color(chart_temp1,temp_serie_in,lv_palette_main(LV_PALETTE_RED));
                  lv_chart_set_series_color(chart_temp1,temp_serie_prev_in,lv_palette_main(LV_PALETTE_GREEN));
                  temp_serie_act_in=temp_serie_prev_in;
            }
            else {
                  lv_chart_set_series_color(chart_temp1,temp_serie_prev_in,lv_palette_main(LV_PALETTE_RED));
                  lv_chart_set_series_color(chart_temp1,temp_serie_in,lv_palette_main(LV_PALETTE_GREEN));
                  temp_serie_act_in=temp_serie_in;
            }
            lv_chart_refresh(chart_temp1);  
            if(temp_serie_act_out == temp_serie_out)
            {
                  lv_chart_set_series_color(chart_temp2,temp_serie_out,lv_palette_main(LV_PALETTE_RED));
                  lv_chart_set_series_color(chart_temp2,temp_serie_prev_out,lv_palette_main(LV_PALETTE_GREEN));
                  temp_serie_act_out=temp_serie_prev_out;
            }
            else {
                  lv_chart_set_series_color(chart_temp2,temp_serie_prev_out,lv_palette_main(LV_PALETTE_RED));
                  lv_chart_set_series_color(chart_temp2,temp_serie_out,lv_palette_main(LV_PALETTE_GREEN));
                  temp_serie_act_out=temp_serie_out;
            }
            lv_chart_refresh(chart_temp2);              
            lvgl_port_unlock();
    }

}

void rex_lvgl_chart_add_data()
{
      
      if (lvgl_port_lock(-1) && chart_temp1 != NULL )
      {
            int32_t * ser_y_points = lv_chart_get_y_array(chart_temp1, temp_serie_act_in);
            int posi=hours()*4 + (minutes()/15);
            ser_y_points[posi]=intern_temp;
            if(posi < (TEMPCHART1_COLUMNS-2)) ser_y_points[posi+1]=0xffff;            
            if(intern_temp > rca_temp1_max) rca_temp1_max=intern_temp;
            else if(intern_temp < rca_temp1_min) rca_temp1_min=intern_temp;
            if(extern_temp > rca_temp2_max) rca_temp2_max=extern_temp;
            else if(extern_temp < rca_temp2_min) rca_temp2_min=extern_temp;
            rex_chart_array_temp1[posi]=intern_temp;
            
            lv_scale_set_total_tick_count(temp1_vscale, 1+ rca_temp1_max - rca_temp1_min);
            lv_chart_set_div_line_count(chart_temp1,1+rca_temp1_max-rca_temp1_min,24);
            lv_chart_set_range(chart_temp1,LV_CHART_AXIS_PRIMARY_Y,rca_temp1_min,rca_temp1_max);  
            lv_scale_set_range(temp1_vscale, rca_temp1_min, rca_temp1_max);             
            //lv_chart_set_next_value(chart_temp1,temp_serie_in,(uint32_t) intern_temp);
            //lv_chart_set_next_value(chart_temp2,temp_serie_out,(uint32_t) extern_temp);   
            
            //lv_chart_add_cursor(chart_temp1,lv_palette_main(LV_PALETTE_RED),LV_DIR_ALL);
      
            lv_chart_refresh(chart_temp1);      
            
            ser_y_points = lv_chart_get_y_array(chart_temp2, temp_serie_act_out);
            ser_y_points[posi]=extern_temp;
            lv_scale_set_total_tick_count(temp2_vscale, 1+ rca_temp2_max - rca_temp2_min);
            lv_scale_set_range(temp2_vscale, rca_temp2_min, rca_temp2_max);            
            lv_chart_set_div_line_count(chart_temp2,1+rca_temp2_max-rca_temp2_min,24);
            lv_chart_set_range(chart_temp2,LV_CHART_AXIS_PRIMARY_Y,rca_temp2_min,rca_temp2_max);  
            lv_chart_refresh(chart_temp2);      
            RexPrintf((char *) "\radded some values to chart");
            lvgl_port_unlock();
    }
}

static void event_chart_temp1(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * chart = (lv_obj_t *) lv_event_get_target(e);

    if(code == LV_EVENT_VALUE_CHANGED) {
        lv_obj_invalidate(chart);
    }
    if(code == LV_EVENT_REFR_EXT_DRAW_SIZE) {
        lv_coord_t * s = (lv_coord_t *) lv_event_get_param(e);
        *s = LV_MAX(*s, 20);
    }
    else if(code == LV_EVENT_DRAW_POST_END) {
        int32_t id = lv_chart_get_pressed_point(chart);
        if(id == LV_CHART_POINT_NONE) return;

        LV_LOG_USER("Selected point %d", (int)id);

        lv_chart_series_t * ser = lv_chart_get_series_next(chart, NULL);
        while(ser) {
            lv_point_t p;
            lv_chart_get_point_pos_by_id(chart, ser, id, &p);

            lv_coord_t * y_array = lv_chart_get_y_array(chart, ser);
            lv_coord_t value = y_array[id];

            char buf[16];
            lv_snprintf(buf, sizeof(buf), LV_SYMBOL_DUMMY"$%d", value);

            lv_draw_rect_dsc_t draw_rect_dsc;
            lv_draw_rect_dsc_init(&draw_rect_dsc);
            draw_rect_dsc.bg_color = lv_color_black();
            draw_rect_dsc.bg_opa = LV_OPA_50;
            draw_rect_dsc.radius = 3;
            draw_rect_dsc.bg_image_src = buf;
            draw_rect_dsc.bg_image_recolor = lv_color_white();

            lv_area_t a;
            a.x1 = chart->coords.x1 + p.x - 20;
            a.x2 = chart->coords.x1 + p.x + 20;
            a.y1 = chart->coords.y1 + p.y - 30;
            a.y2 = chart->coords.y1 + p.y - 10;


            lv_layer_t * draw_ctx =(lv_layer_t *) lv_event_get_layer(e);
            lv_draw_rect(draw_ctx, &draw_rect_dsc, &a);

            ser = lv_chart_get_series_next(chart, ser);
        }
    }
    else if(code == LV_EVENT_RELEASED) {
        lv_obj_invalidate(chart);
    }
}

void rex_lvgl_temp_chart(void)
{
    chart_temp1 = lv_chart_create(lv_screen_active());
    int von,bis;
    rex_lvgl_display_banner("Temp Wohnzimmer", TEMPCHART1_POSX, 20, TEMPCHART1_LENGTH, 25, LV_PALETTE_BLUE, LV_PALETTE_DEEP_ORANGE);    
    lv_obj_set_size(chart_temp1, TEMPCHART1_LENGTH, 150);
    //lv_obj_center(chart);
    lv_obj_set_x(chart_temp1,TEMPCHART1_POSX);
    lv_obj_set_y(chart_temp1, 35);
    lv_chart_set_type(chart_temp1, LV_CHART_TYPE_LINE);   /*Show lines and points too*/
    lv_obj_add_event_cb(chart_temp1, event_chart_temp1, LV_EVENT_ALL, NULL);

    lv_obj_refresh_ext_draw_size(chart_temp1);
    lv_chart_set_point_count(chart_temp1,96);
    lv_chart_set_div_line_count(chart_temp1,1+rca_temp1_max-rca_temp1_min,25);
    temp_serie_in = lv_chart_add_series(chart_temp1, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);    
    temp_serie_prev_in = lv_chart_add_series(chart_temp1, lv_palette_main(LV_PALETTE_RED), LV_CHART_AXIS_PRIMARY_Y);    
    lv_chart_set_range(chart_temp1,LV_CHART_AXIS_PRIMARY_Y,rca_temp1_min,rca_temp1_max);       
    temp_serie_act_in= temp_serie_in;
    lv_chart_refresh(chart_temp1); /*Required after direct set*/

      // Horizontale Skala
    lv_obj_t * scale = lv_scale_create(lv_screen_active());
    lv_obj_set_size(scale, TEMPCHART1_LENGTH-26, 30);
    lv_scale_set_mode(scale, LV_SCALE_MODE_HORIZONTAL_BOTTOM);
    lv_obj_set_pos(scale,TEMPCHART1_POSX+13,180);

    lv_scale_set_label_show(scale, true);

    lv_scale_set_total_tick_count(scale, 25);
    lv_scale_set_major_tick_every(scale, 1);

    lv_obj_set_style_length(scale, 5, LV_PART_ITEMS);
    lv_obj_set_style_length(scale, 10, LV_PART_INDICATOR);
    lv_scale_set_range(scale, 0, 24);
    temp1_hscale=scale;

     // Vertikale Skala  
    scale = lv_scale_create(lv_screen_active());
    lv_obj_set_size(scale, 20, 126);
    lv_scale_set_mode(scale, LV_SCALE_MODE_VERTICAL_LEFT);
    lv_obj_set_pos(scale,TEMPCHART1_POSX-15,48);
    lv_scale_set_label_show(scale, true);

    lv_scale_set_total_tick_count(scale, (rca_temp1_max - rca_temp1_min) +1);
    lv_scale_set_major_tick_every(scale, 1);

    lv_obj_set_style_length(scale, 5, LV_PART_ITEMS);
    lv_obj_set_style_length(scale, 10, LV_PART_INDICATOR);
    lv_scale_set_range(scale, rca_temp1_min, rca_temp1_max);
    temp1_vscale=scale;


}



void rex_lvgl_temp_chart(int pox,int posy,int wid,int hei)
{
    chart_temp1 = lv_chart_create(lv_screen_active());
    int von,bis;
    rex_lvgl_display_banner("Temp Wohnzimmer", TEMPCHART1_POSX, 20, TEMPCHART1_LENGTH, 25, LV_PALETTE_BLUE, LV_PALETTE_DEEP_ORANGE);    
    lv_obj_set_size(chart_temp1, TEMPCHART1_LENGTH, 150);
    //lv_obj_center(chart);
    lv_obj_set_x(chart_temp1,TEMPCHART1_POSX);
    lv_obj_set_y(chart_temp1, 35);
    lv_chart_set_type(chart_temp1, LV_CHART_TYPE_LINE);   /*Show lines and points too*/
      lv_obj_add_event_cb(chart_temp1, event_chart_temp1, LV_EVENT_ALL, NULL);
    lv_obj_refresh_ext_draw_size(chart_temp1);
    lv_chart_set_point_count(chart_temp1,96);
    lv_chart_set_div_line_count(chart_temp1,1+rca_temp1_max-rca_temp1_min,25);
    temp_serie_in = lv_chart_add_series(chart_temp1, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);    
    temp_serie_prev_in = lv_chart_add_series(chart_temp1, lv_palette_main(LV_PALETTE_RED), LV_CHART_AXIS_PRIMARY_Y);    
    lv_chart_set_range(chart_temp1,LV_CHART_AXIS_PRIMARY_Y,rca_temp1_min,rca_temp1_max);       
    lv_chart_refresh(chart_temp1); /*Required after direct set*/

      // Horizontale Skala
    lv_obj_t * scale = lv_scale_create(lv_screen_active());
    lv_obj_set_size(scale, TEMPCHART1_LENGTH-26, 30);
    lv_scale_set_mode(scale, LV_SCALE_MODE_HORIZONTAL_BOTTOM);
    lv_obj_set_pos(scale,TEMPCHART1_POSX+13,180);

    lv_scale_set_label_show(scale, true);

    lv_scale_set_total_tick_count(scale, 25);
    lv_scale_set_major_tick_every(scale, 1);

    lv_obj_set_style_length(scale, 5, LV_PART_ITEMS);
    lv_obj_set_style_length(scale, 10, LV_PART_INDICATOR);
    lv_scale_set_range(scale, 0, 24);
    temp1_hscale=scale;

     // Vertikale Skala  
    scale = lv_scale_create(lv_screen_active());
    lv_obj_set_size(scale, 20, 126);
    lv_scale_set_mode(scale, LV_SCALE_MODE_VERTICAL_LEFT);
    lv_obj_set_pos(scale,TEMPCHART1_POSX-15,48);
    lv_scale_set_label_show(scale, true);

    lv_scale_set_total_tick_count(scale, (rca_temp1_max - rca_temp1_min) +1);
    lv_scale_set_major_tick_every(scale, 1);

    lv_obj_set_style_length(scale, 5, LV_PART_ITEMS);
    lv_obj_set_style_length(scale, 10, LV_PART_INDICATOR);
    lv_scale_set_range(scale, rca_temp1_min, rca_temp1_max);
    temp1_vscale=scale;


}

void rex_lvgl_temp_chart_out()
{
    chart_temp2 = lv_chart_create(lv_screen_active());
    rex_lvgl_display_banner("Temp Terasse", TEMPCHART1_POSX, 220, TEMPCHART1_LENGTH, 25, LV_PALETTE_BLUE, LV_PALETTE_DEEP_ORANGE);    
    lv_obj_set_size(chart_temp2, TEMPCHART1_LENGTH, 150);
    //lv_obj_center(chart);
    lv_obj_set_x(chart_temp2,TEMPCHART1_POSX);
    lv_obj_set_y(chart_temp2, 230);
    lv_chart_set_type(chart_temp2, LV_CHART_TYPE_LINE);   /*Show lines and points too*/
    lv_chart_set_point_count(chart_temp2,96);
    lv_chart_set_div_line_count(chart_temp2,1 + rca_temp2_max-rca_temp2_min,25);
    temp_serie_out = lv_chart_add_series(chart_temp2, lv_palette_main(LV_PALETTE_GREEN), LV_CHART_AXIS_PRIMARY_Y);  
    temp_serie_prev_out=lv_chart_add_series(chart_temp2, lv_palette_main(LV_PALETTE_RED), LV_CHART_AXIS_PRIMARY_Y);       
    lv_chart_set_range(chart_temp2,LV_CHART_AXIS_PRIMARY_Y,rca_temp2_min,rca_temp2_max);     
    lv_chart_refresh(chart_temp2); /*Required after direct set*/

       // Vertikale Skala  
    lv_obj_t * scale = lv_scale_create(lv_screen_active());
    lv_obj_set_size(scale, 20, 126);
    lv_scale_set_mode(scale, LV_SCALE_MODE_VERTICAL_LEFT);
    lv_obj_set_pos(scale,TEMPCHART1_POSX-15,240);
    lv_scale_set_label_show(scale, true);

    lv_scale_set_total_tick_count(scale, (rca_temp2_max - rca_temp2_min) +1);
    lv_scale_set_major_tick_every(scale, 1);

    lv_obj_set_style_length(scale, 5, LV_PART_ITEMS);
    lv_obj_set_style_length(scale, 10, LV_PART_INDICATOR);
    lv_scale_set_range(scale, rca_temp2_min, rca_temp2_max);
    temp_serie_act_out = temp_serie_out;    
    temp2_vscale=scale;
}
#endif


void tft4840lvgl_setup()
{
      //Serial.begin(115200);
      RexPrintfln((char *) "ESP32P4 MIPI DSI LVGL");
#if (USE_JD9165)
      jd9165_setup();
#else
      rex_lvgl_init();
#endif
      rex_lvgl_mainapp();
      // lv_example_chart_8();
      //     lv_task_handler();
      //lv_tick_inc(3); // 3ms
}

static void event_handler(lv_event_t *e)
{
      lv_obj_t *obj = lv_event_get_target_obj(e);
      LV_UNUSED(obj);
      LV_LOG_USER("Button %d clicked", (int)lv_obj_get_index(obj));
}

///=================================================================
///@brief uint8_t *read_image_from_sd(const char *filename)
///=================================================================
lv_obj_t *dia_win,*win;

void lv_example_win(void)
{

      win = lv_image_create(lv_screen_active());
      lv_obj_set_height(win,240);
      lv_obj_set_width(win,320);
      lv_obj_set_pos(win,380,240);
      //lv_obj_set_height(wp,240);
      //lv_obj_set_width(wp,320);
      //lv_obj_set_pos(win,0,0);
      LV_LOG_INFO("\r\n PNG \r\n");
      lv_image_set_src(win, "A:/test.jpg");
      //lv_obj_center(wp);
}

//extern void rex_lv_image_set_src(lv_obj_t * obj, const void * src);
// load JPEG into std::vector<uint8_t> image_buf

void org_rex_lvgl_jpgtest()
{
    lv_obj_t *img_obj = lv_img_create(lv_scr_act());

    static const lv_image_dsc_t img_direction = {
    .header = {
        .magic = LV_IMAGE_HEADER_MAGIC,
        .cf = LV_COLOR_FORMAT_RGB565,
        .flags = 0,
        .w = 320,
        .h = 240,
        .stride = 0,
    },
    .data_size = jpg_size,
    .data = (const uint8_t *)jpg_buffer
    };
    lv_obj_set_pos(img_obj,480,240);
    lv_image_set_src(img_obj, &img_direction);
}

lv_obj_t *img_obj,*img_obj2=NULL;
//_bilder images[JBUFFERSIZE];

lv_image_dsc_t img_direction;

#if (DONT_USE_SPIRAMBUFFER4JPG)
void rex_lvgl_jpgtest()
{
    img_obj = lv_img_create(lv_scr_act());

    static const lv_image_dsc_t img_direction = {
    .header = {
        .magic = LV_IMAGE_HEADER_MAGIC,
        .cf = LV_COLOR_FORMAT_RGB565,
        .flags = 0,
        .w = 320,
        .h = 240,
        .stride = 0,
    },
    .data_size = jpg_size,
    .data = (const uint8_t *)jpg_buffer
    };

    //lv_obj_set_width(img_obj,320);
    //lv_obj_set_height(img_obj,240);
    
    lv_obj_set_pos(img_obj,420,240);
    lv_image_set_src(img_obj, &img_direction);
}
#else

void rex_lvgl_jpgtest(int pos=0)
{
    if(pos > JBUFFERSIZE || pos > filelist.filecnt) return;
    if(img_obj2 != NULL) lv_obj_delete(img_obj2);
    img_obj2 = lv_img_create(lv_scr_act());

    img_direction = {
    .header = {
        .magic = LV_IMAGE_HEADER_MAGIC,
        .cf = LV_COLOR_FORMAT_RGB565,
        .flags = 0,
        .w = 320,
        .h = 240,
        .stride = 0,
    },
    .data_size = images[pos].imagesize,
    .data = images[pos].imagebuffer
    };

    //lv_obj_set_width(img_obj,320);
    //lv_obj_set_height(img_obj,240);
    
    lv_obj_set_pos(img_obj2,420,240);
    lv_image_set_src(img_obj2, &img_direction);
}

#endif
void lv_diashow(int pos=0)          // pos = position in ImagesBuffer
{

   if (lvgl_port_lock(-1))
   {
      if(win) lv_obj_delete(win);
      //RexPrintf("\r\nIn DIASHOW %d\r\n",pos);
      rex_lvgl_jpgtest(pos);
  
      //RexPrintf()
      lvgl_port_unlock();
      }
}      

void rex_lvgl_CAM_show()
{
    if(win != NULL) { lv_obj_delete(win); win = NULL; }// delete old Pic if exist
    if(img_obj != NULL) lv_obj_delete(img_obj);
    img_obj = lv_img_create(lv_scr_act());
    static const lv_image_dsc_t img_direction = {
    .header = {
        .magic = LV_IMAGE_HEADER_MAGIC,
        .cf = LV_COLOR_FORMAT_RGB565,
        .flags = 0,
        .w = 640,
        .h = 480,
        .stride = 0,
    },
    .data_size = cambufflen,
    .data = (const uint8_t *)cambuffer
    };
    lv_obj_set_pos(img_obj,10,290);
    lv_image_set_src(img_obj, &img_direction);
}

void draw16bitRGBBitmap(uint32_t x,uint32_t y , uint16_t * buffel,uint32_t w,uint32_t h)
{
            RexPrintf("\r\nIN DRAW\r\n");
   if (lvgl_port_lock(-1))
   {
    lv_obj_t *img_obj = lv_img_create(lv_scr_act());

    img_direction = {
    .header = {
        .magic = LV_IMAGE_HEADER_MAGIC,
        .cf = LV_COLOR_FORMAT_RGB565,
        .flags = 0,
        .w = w,
        .h = h,
        .stride = 0,
    },
    .data_size = 0,
    .data = (uint8_t *) buffel
    };

    //lv_obj_set_width(img_obj,320);
    //lv_obj_set_height(img_obj,240);
    
    lv_obj_set_pos(img_obj,10,280);
    lv_image_set_src(img_obj, &img_direction);
    lvgl_port_unlock();
  }    
}


void lv_example_tjpgd_12(void)
{
      lv_obj_t *wp;

      wp = lv_image_create(lv_screen_active());
      /* Assuming a File system is attached to letter 'A'
       * E.g. set LV_USE_FS_STDIO 'A' in lv_conf.h */
      LV_LOG_INFO("\r\n PNG \r\n");
      lv_image_set_src(wp, "B:/test.jpg");
      //if(!wp) lv_image_set_src(wp, "B:/test.jpg");
      lv_image_set_align(wp,LV_IMAGE_ALIGN_TOP_RIGHT );
      lv_obj_center(wp);
}

int cnter = 0;

void rex_lvgl_memory()
{
      char dumsel[10];
      if (lvgl_port_lock(-1))
      {      
      sprintf(dumsel,"%d",ESP.getFreeHeap());
      lv_label_set_text(memory_obj,dumsel);
      sprintf(dumsel,"%d",ESP.getFreePsram());
      lv_label_set_text(psram_obj,dumsel);      
      lvgl_port_unlock();     
      }
}

void gfx_loop();

void lvgl_loop()
{
      //gfx_loop();
      static float oetemp = -1, oitemp = -1, variot[MAXVARIOTEMPS] = {-1, -1, -1, -1, -1};
      lv_palette_t coli;
      char dumsel[20];
      // if(cnter==0)load_image_from_sd("/test.jpg", 220,240);
      cnter = 1;
      // return;
      //  Check temps and update when changed

      rex_lvgl_button_handler();
      for (int z = 0; z < MAXVARIOTEMPS; z++)
      {
            if (variot[z] != variotemp[z])
            {
                  variot[z] = variotemp[z];

                  switch (z)
                  {
                  case 0:
                  case 1:
                        if (variotemp[z] <= 0)
                              coli = LV_PALETTE_RED;
                        else if (variotemp[z] <= 10)
                              coli = LV_PALETTE_LIGHT_BLUE;
                        else if (variotemp[z] <= 30)
                              coli = LV_PALETTE_GREEN;
                        else if (variotemp[z] <= 40)
                              coli = LV_PALETTE_ORANGE;
                        else
                              coli = LV_PALETTE_RED;
                        sprintf(dumsel, "%2.1f°C", variotemp[z]);
                        break;

                  case 2:
                        if (variotemp[z] <= 30)
                              coli = LV_PALETTE_RED;
                        else if (variotemp[z] <= 45)
                              coli = LV_PALETTE_LIGHT_BLUE;
                        else if (variotemp[z] <= 80)
                              coli = LV_PALETTE_GREEN;
                        else if (variotemp[z] <= 92)
                              coli = LV_PALETTE_ORANGE;
                        else
                              coli = LV_PALETTE_RED;
                        sprintf(dumsel, "%.0f %%", variotemp[z]);
                        break;
                  case 3:
                        if (variotemp[z] <= 600)
                              coli = LV_PALETTE_GREEN;
                        else if (variotemp[z] <= 1000)
                              coli = LV_PALETTE_ORANGE;
                        else
                              coli = LV_PALETTE_RED;
                        sprintf(dumsel, "%.0f ppb", variotemp[z]);
                        break;
                  case 4:
                        if (variotemp[z] <= 300)
                              coli = LV_PALETTE_GREEN;
                        else if (variotemp[z] <= 600)
                              coli = LV_PALETTE_ORANGE;
                        else
                              coli = LV_PALETTE_RED;
                        sprintf(dumsel, "%.0f ppm", variotemp[z]);
                        break;
                  default:
                        break;
                  }

                  // sprintf(dumsel, "%2.1f°C", variotemp[z]);
                  if (lvgl_port_lock(-1))
                  {
                        lv_obj_set_style_bg_color(variotemp_obj[z], lv_palette_main(coli), LV_PART_MAIN);
                        lv_label_set_text(variotemp_obj[z], dumsel);

                        // rex_lvgl_tempcharadd(extern_temp);

                        // rex_lvgl_display_box(dumsel, 210,220,250,60,LV_PALETTE_BROWN,LV_PALETTE_DEEP_PURPLE);
                        //           lv_example_tjpgd_1();
                        lvgl_port_unlock();
                  }
            }
            yield();
      }
      yield();
      if (oetemp != extern_temp)
      {
            oetemp = extern_temp;
            sprintf(dumsel, "%2.1f°C", extern_temp);
            if (extern_temp <= 0)
                  coli = LV_PALETTE_RED;
            else if (extern_temp <= 10)
                  coli = LV_PALETTE_LIGHT_BLUE;
            else if (extern_temp <= 30)
                  coli = LV_PALETTE_GREEN;
            else if (extern_temp <= 40)
                  coli = LV_PALETTE_ORANGE;
            else
                  coli = LV_PALETTE_RED;
            if (lvgl_port_lock(-1))
            {
                  lv_obj_set_style_bg_color(extern_temp_obj, lv_palette_main(coli), LV_PART_MAIN);
                  lv_label_set_text(extern_temp_obj, dumsel);
                  // rex_lvgl_tempcharadd(extern_temp);

                  // rex_lvgl_display_box(dumsel, 210,220,250,60,LV_PALETTE_BROWN,LV_PALETTE_DEEP_PURPLE);
                  //           lv_example_tjpgd_1();
                  lvgl_port_unlock();
            }
      }
      else if (oitemp != intern_temp)
      {
            oitemp = intern_temp;
            sprintf(dumsel, "%2.1f°C", intern_temp);
            if (intern_temp <= 5)
                  coli = LV_PALETTE_LIGHT_BLUE;
            else if (intern_temp <= 30)
                  coli = LV_PALETTE_GREEN;
            else
                  coli = LV_PALETTE_RED;
            if (lvgl_port_lock(-1))
            {
                  lv_obj_set_style_bg_color(innen_temp_obj, lv_palette_main(coli), LV_PART_MAIN);
                  lv_label_set_text(innen_temp_obj, dumsel);

                  // rex_lvgl_display_box(dumsel, 210,220,250,60,LV_PALETTE_BROWN,LV_PALETTE_DEEP_PURPLE);
                  //           lv_example_tjpgd_1();
                  lvgl_port_unlock();
            }
      }
      rex_lvgl_mqtt_aktualisiert = 0;
      //lv_task_handler();
}

void rex_lvgl_clock()
{
      if (lvgl_port_lock(-1))
      {
            char dumsel[12];
            sprintf(dumsel, "%.02d:%.02d:%.02d", hours(), minutes(), seconds());
            lv_label_set_text(clock_obj, dumsel);

            // rex_lvgl_display_box(dumsel, 210,220,250,60,LV_PALETTE_BROWN,LV_PALETTE_DEEP_PURPLE);
            //           lv_example_tjpgd_1();
            lvgl_port_unlock();
      }
}


#else

/*
void tft4840lvgl_setup()
{
}

void lvgl_loop()
{
}

void rex_lvgl_clock()
{
}
*/
#endif