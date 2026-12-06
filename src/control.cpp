//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"

extern char subscribe_root[];

uint64_t temp_station_config;
rem_stat *rem_station = NULL, *rem_base = NULL;
int stations_cnt = 0;

void init_remstation() // init , all local station;
{
  rem_station = new rem_stat;
  rem_base = rem_station;
  stations_cnt = 0;
}

void create_initial_rem_station_entry()
{

  // Common Entry
  if (rem_base == NULL)
    init_remstation();
  strcpy(rem_station->stname, machine.c_str());
  strcpy(rem_station->ChipId, ChipID);
  rem_station->rem_station_config = station_config;
}

rem_stat *find_rem_stat(char *stname)
{
  int foundi = 0;
  rem_stat *remmi = rem_base;
  do
  {
    if (!strcmp(remmi->stname, stname))
      return remmi;
    if (remmi->next != NULL)
      remmi = remmi->next;
    else
      foundi = 1;
  } while (!foundi);
  return NULL;
}

rem_stat *find_or_create_rem_stat(rem_stat *remsi)
{
  bool foundi = 0;
  rem_stat *remmi = rem_base;

  while (remmi->prev != NULL)
    remmi = remmi->prev;
  do
  {
    //    RexPrintf((char *) "Vergleich %s - %s",remmi->stname,remsi->stname);
    if (!strcmp(remmi->stname, remsi->stname))
      return remmi;
    if (remmi->next != NULL)
      remmi = remmi->next;
    else
      foundi = 1;
  } while (!foundi);
  // not found, create new item
  RexPrintf((char *) "Station Not found , create new %s\n", remsi->stname);
  remmi->next = new rem_stat;
  strcpy(remmi->next->stname, remsi->stname);
  remmi->next->prev = remmi;
  remmi->next->messung = NULL;
  // SQL_CreateStation(remsi->stname);
  return remmi->next;
}

rem_stat *find_or_create_rem_stat(char *machine)
{
  bool foundi = 0;
  rem_stat *remmi = rem_base;
  while (remmi->prev != NULL)
    remmi = remmi->prev;
  do
  {
    //    RexPrintf((char *) "Vergleich %s - %s",remmi->stname,remsi->stname);
    if (!strcmp(remmi->stname, machine))
      return remmi;
    if (remmi->next != NULL)
      remmi = remmi->next;
    else
      foundi = 1;
  } while (!foundi);
  // not found, create new item
  RexPrintf((char *) "Station Not found , create new %s\n", machine);
  remmi->next = new rem_stat;
  strcpy(remmi->next->stname, machine);
  remmi->next->prev = remmi;
  remmi->next->messung = NULL;
  return remmi->next;
}

rem_stat *find_rem_stat(rem_stat *remsi)
{
  bool foundi = 0;
  rem_stat *remmi = rem_base;
  while (remmi->prev != NULL)
    remmi = remmi->prev;
  do
  {
    //    RexPrintf((char *) "Vergleich %s - %s",remmi->stname,remsi->stname);
    if (!strcmp(remmi->stname, remsi->stname))
      return remmi;
    if (remmi->next != NULL)
      remmi = remmi->next;
    else
      foundi = 1;
  } while (!foundi);
  return NULL;
}

rem_stat *find_rem_statm(char *machine)
{
  bool foundi = 0;
  rem_stat *remmi = rem_base;
  while (remmi->prev != NULL)
    remmi = remmi->prev;
  do
  {
    //    RexPrintf((char *) "Vergleich %s - %s",remmi->stname,remsi->stname);
    if (!strcmp(remmi->stname, machine))
      return remmi;
    if (remmi->next != NULL)
      remmi = remmi->next;
    else
      foundi = 1;
  } while (!foundi);
  return NULL;
}
/*
rem_stat *new_rem_stat(char *machine,char *ivalue)
{
  rem_stat *remmi=rem_base;
  while(remmi->next != NULL) remmi=remmi->next;
  remmi->next = new rem_stat;
  remmi->next->prev=remmi;
  strcpy(remmi->next->stname,machine);
  remmi->next->rem_station_config=Char_to_Bit64(ivalue);
  stations_cnt++;
  RexPrintf((char *) "\rNew station found %s",machine);
  return remmi->next;
}
*/
rem_stat *new_rem_stat(char *machine)
{
  rem_stat *remmi = rem_base;
  while (remmi->next != NULL)
    remmi = remmi->next;
  remmi->next = new rem_stat;
  remmi->next->prev = remmi;
  strcpy(remmi->next->stname, machine);
  stations_cnt++;
  RexPrintf((char *) "\rNew station found %s", machine);
  return remmi->next;
}

rem_stat *new_rem_stat(char *machine, char *iraum)
{
  rem_stat *remmi = rem_base;
  while (remmi->next != NULL)
    remmi = remmi->next;
  remmi->next = new rem_stat;
  remmi->next->prev = remmi;
  strcpy(remmi->next->stname, machine);
  strcpy(remmi->next->ort, iraum);
  stations_cnt++;
  RexPrintf((char *) "\rNew station found %s", machine);
  return remmi->next;
}

rem_stat *new_rem_stat(rem_stat *remsi)
{
  rem_stat *remmi = rem_base;
  while (remmi->next != NULL)
    remmi = remmi->next;
  remmi->next = new rem_stat;
  remmi->next->prev = remmi;
  strcpy(remmi->next->stname, remsi->stname);
  strcpy(remmi->next->ChipId, remsi->ChipId);
  remmi->next->rem_station_config = remsi->rem_station_config;
  stations_cnt++;
  RexPrintf((char *) "\rNew station found %s %d", remsi->stname, stations_cnt);
  return remmi->next;
}
/*
void check_for_new_station(char *stname,char *ivalue)
{
 rem_stat *remmis=find_or_create_rem_stat(stname);
// if(remmis != NULL) RexPrintf((char *) "\r Suche %s , finde %s",machine,remmis->stname);
// else new_rem_stat(machine , ivalue);
 //if(remmis == NULL) new_rem_stat(stname , ivalue);
 RexPrintf((char *) "\r Station : %s, ID : %s\n",stname,ivalue);
}
*/
void remstat_set_chipid(rem_stat *remsi)
{
  rem_stat *remmis = find_or_create_rem_stat(remsi);

  strcpy(remmis->ChipId, remsi->ChipId);
}

void remstat_set_IP(rem_stat *remsi)
{
  rem_stat *remmis = find_or_create_rem_stat(remsi);
  strcpy(remmis->IP, remsi->IP);
  //   RexPrintf((char *) "Set IP : %s",remmis->IP);
}

void remstat_set_device(rem_stat *remstti, werte *remwert)
{
  bool foundy = 0;
  werte *messi;
  rem_stat *remsi = find_or_create_rem_stat(remstti);

  // String dummy=remsi->geraetegruppe;
  strcpy(remsi->ort, remstti->ort);
  strcpy(remsi->stname, remstti->stname);
  strcpy(remsi->geraetegruppe, remstti->geraetegruppe);
  messi = remsi->messung;
  if (messi != NULL)
    while (messi->prev != NULL)
      messi = messi->prev;
  if (messi == NULL)
  {
    messi = new werte;
    remsi->messung = messi;
    strcpy(messi->devicename, remwert->devicename);
    strcpy(messi->wert, remwert->wert);
    //messi->intern_status = remwert->intern_status;
    if(bitRead64(ext_station_config,CONFIG_HAS_LANGZEITMESSUNG))
    {
      if (strstr(remwert->devicename, "1W_") || strstr(remwert->devicename, "ESN") || strstr(remwert->devicename, "ADC"))
      {
          RexPrintf((char *) "\r ERST Device %s - %s Wert %s 1WIRE/ESN ?",remstti->stname,remwert->devicename,remwert->wert);
          bitSet(messi->intern_status, LANGZEITMESSUNG);
          bitSet(messi->intern_status, SQLENABLELOGGER);              
          messi->longtermmessung= new db_day(messi);
      }    
      else{
          bitClear(messi->intern_status, LANGZEITMESSUNG);
          bitClear(messi->intern_status, SQLENABLELOGGER);       
      }
    }
#if (USE_SQL)    
    if (bitRead64(ext_station_config, CONFIG_HAS_SQLBASE))
    {
      SQL_SensorData(remsi->stname, remsi->IP, remwert->devicename, remwert->wert);
      bitSet(messi->intern_status, SQLENTRY_IS_FOUND);
      if (bitRead(remwert->intern_status, SQLENABLELOGGER))
      {
        SQL_Logger(remsi->stname, remwert->devicename, remwert->wert);
      }
    }
#endif    
    //       RexPrintf((char *) "\r ERST Device %s - %s Wert %s",remmis->stname,remwert->devicename,remwert->wert);
  }
  else
  { // suche
    do
    {
      //           RexPrintf((char *) " Device %s exist",messi->devicename);
      if (!strcmp(messi->devicename, remwert->devicename)) // found
      {
        if (strcmp(messi->wert, remwert->wert))
        {
          strcpy(messi->wert, remwert->wert);
          RexPrintf((char *) "\rStation %s Device %s neuer Wert %s", remsi->stname, remwert->devicename, remwert->wert);
#if (USE_SQL)          
          if (bitRead64(ext_station_config, CONFIG_HAS_SQLBASE))
          {

            SQL_SensorData(remsi->stname, remsi->IP, remwert->devicename, remwert->wert);
            bitSet(messi->intern_status, SQLENTRY_IS_FOUND);
            if (bitRead(remwert->intern_status, SQLENABLELOGGER))
            //                    if(bitRead(remwert->intern_status,SQLENABLELOGGER) || dummy.indexOf("1W_") || dummy.indexOf("ESN"))
            {
              SQL_Logger(remsi->stname, remwert->devicename, remwert->wert);
              // bitSet(remwert->intern_status,SQLENABLELOGGER);
            }
          }
#endif          
        }
        //
        //            else RexPrintf((char *) "\rStation %s Device %s sameww Value %s",remmis->stname,remwert->devicename,remwert->wert);
        return;
      }
      if (messi->next != NULL)
        messi = messi->next;
      else
        foundy = 2;
    } while (!foundy);
    //       if(foundy == 2)

    //   while(messi->next != NULL) messi=messi->next;
    messi->next = new werte;
    messi->next->prev = messi;
    messi = messi->next;
    strcpy(messi->devicename, remwert->devicename);
    strcpy(messi->wert, remwert->wert);
    //messi->intern_status = remwert->intern_status;
    if(bitRead64(ext_station_config,CONFIG_HAS_LANGZEITMESSUNG))
    {
      if (strstr(remwert->devicename, "1W_") || strstr(remwert->devicename, "ESN") || strstr(remwert->devicename, "ADC"))
      {
          bitSet(messi->intern_status, LANGZEITMESSUNG);
          bitSet(messi->intern_status, SQLENABLELOGGER);        
          messi->longtermmessung= new db_day(messi);
      }    
      else{
          bitClear(messi->intern_status, LANGZEITMESSUNG);
          bitClear(messi->intern_status, SQLENABLELOGGER);       
      }
  }
#if (USE_SQL)  
    if (bitRead64(ext_station_config, CONFIG_HAS_SQLBASE))
    {
      SQL_SensorData(remsi->stname, remsi->IP, remwert->devicename, remwert->wert);
      if (bitRead(remwert->intern_status, SQLENABLELOGGER))
      //           if(bitRead(remwert->intern_status,SQLENABLELOGGER) || (remwert->devicename[0] == '1' && remwert->devicename[1] == 'W' && remwert->devicename[2] == '_'))
      {
        SQL_Logger(remsi->stname, remwert->devicename, remwert->wert);
      }
    }
#endif      
    // remmis->messung=messi;
  }

}

void remstat_set_runtime(rem_stat *remsi)
{
  rem_stat *remmis = find_or_create_rem_stat(remsi);

  remmis->runtime = remsi->runtime;
}

void remstat_add_daily_value()
{
  rem_stat *remmi = rem_base;
  if(remmi == NULL || !(bitRead64(ext_station_config,CONFIG_HAS_LANGZEITMESSUNG))) return;
  while (remmi->prev != NULL)
    remmi = remmi->prev;
  while(remmi->next != NULL)
  {
    
      werte *mymess=remmi->messung;
      if(mymess != NULL)
//      if(mymess != NULL )
      {
        while(mymess->prev != NULL) mymess=mymess->prev;
        while(mymess != NULL)
        {
          if(bitRead(mymess->intern_status,LANGZEITMESSUNG)){  mymess->longtermmessung->add(atof(mymess->wert)); RexPrintf((char *) "Statusbit:%X ",mymess->intern_status); }
          mymess=mymess->next;
        }
      } 

    remmi=remmi->next;
  }

}

void remstat_set_config(rem_stat *remsi)
{
  rem_stat *remmis = find_or_create_rem_stat(remsi);

  remmis->rem_station_config = remsi->rem_station_config;
}
void remstat_set_ext_config(rem_stat *remsi)
{
  rem_stat *remmis = find_or_create_rem_stat(remsi);

  remmis->rem_ext_station_config = remsi->rem_ext_station_config;
}
void check_for_new_station(rem_stat *remsi)
{
  rem_stat *remmis = find_or_create_rem_stat(remsi);
  // if(remmis != NULL) RexPrintf((char *) "\r Suche %s , finde %s",machine,remmis->stname);
  // else new_rem_stat(machine , ivalue);
  if (remmis == NULL)
    new_rem_stat(remsi);
  // sprintf(remsi->timestamp,"%0.2d%0.2d%0.2d%0.2d%0.2d%2d",hours(),minutes(),seconds(),days(),months(),years()-2000);
  // RexPrintf(remsi->timestamp);
  // RexPrintf((char *) "\r Chipid : %s, ID : %s\n",chipid,ivalue);
}
