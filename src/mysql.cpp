#include "rex.h"

/*
Rexomat mysql client , um eigene und über MQTT empfangene stationen und Werte in einer DB zu speichern
In Table rexomaten wird für jede Station : Name , IP, configdaten, erste und letzte Login gespeichert
Zusätzlich werden alle 1Wire & ESN Sensor werte in einer täglich neuen LOG Tabelle gespeichert


*/

// #include "defines.h"
#if (USE_SQL)
#include <ESP32_MySQL.h>

// Select the static Local IP address according to your local network
// IPAddress sqlserverIP(192, 168, 2, 222);

#define USING_HOST_NAME false // true

uint16_t sqlport = 3306; // 3306;

char sqluser[12] = SQLUSER;     // MySQL user login username
char sqlpassword[12] = SQLPASS; // MySQL user login sqlpassword

char default_database[16] = ESPDATABSE; //"test_arduino";
char default_table[] = "rexomaten";     //"test_arduino";

String default_value = machine;

// Sample query
String INSERT_SQL = String("INSERT INTO ") + default_database + "." + default_table + " (Rexomat,Ipaddr) VALUES (";

ESP32_MySQL_Connection conn((Client *)&client);

ESP32_MySQL_Query *query_mem;

bool SQLcreateRexomaten() // Initiale stations Tabelle
{
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);
  if (conn.connectNonBlocking(sqlserverIP, sqlport, sqluser, sqlpassword) == RESULT_FAIL)
    return false;
  // Create Main table
  String DBCreate_SQL = "CREATE TABLE ESPDATA.rexomaten (`Rexomat` char(16) NOT NULL DEFAULT 'unknown',`Ipaddr` char(16) NOT NULL DEFAULT '127.0.0.1',`Configbits` bigint(8) DEFAULT NULL,"
                        "`ExtConfigbits` bigint(8) DEFAULT NULL,`firstlogin` timestamp NULL DEFAULT current_timestamp(),`lastupdate` timestamp NULL DEFAULT NULL,PRIMARY KEY (`Ipaddr`,`Configbits`,`ExtConfigbits`));";
  int x = query_mem.execute(DBCreate_SQL.c_str());
  // RexPrintf((char *) "\rSQL Createtable Return %d ",x);
  conn.close();
  return x;
}

bool SQLcreateTable(char *tablename)
{
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);
  if (conn.connectNonBlocking(sqlserverIP, sqlport, sqluser, sqlpassword) == RESULT_FAIL)
    return false;
  // Create Subtable for each founded device
  String DBCreate_SQL = String("CREATE TABLE ") + default_database + "." + tablename + "(Sensor varchar(16) NOT NULL, Wert varchar(8), lastupdate TIMESTAMP, PRIMARY KEY (Sensor));";
  int x = query_mem.execute(DBCreate_SQL.c_str());
  // RexPrintf((char *) "\rSQL Createtable Return %d ",x);
  conn.close();
  return x;
}

bool SQLcreateTable(rem_stat *remsi)
{
  int x;
  if (bitRead(remsi->intern_status, SQLENTRY_IS_FOUND))
  {
    RexPrintf((char *) "\rTable $s exists,skip", remsi->stname);
    return true;
  }
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);
  if (conn.connectNonBlocking(sqlserverIP, sqlport, sqluser, sqlpassword) == RESULT_FAIL)
    return false;
  // Create Subtable for each founded device
  String DBCreate_SQL = String("CREATE TABLE ") + default_database + "." + String(remsi->stname) + "(Sensor varchar(16) NOT NULL, Wert varchar(8), lastupdate TIMESTAMP, PRIMARY KEY (Sensor));";
  x = query_mem.execute(DBCreate_SQL.c_str());
  bitSet(remsi->intern_status, SQLENTRY_IS_FOUND);
  RexPrintfln(DBCreate_SQL);
  // RexPrintf((char *) "\rSQL Createtable Return %d ",x);
  conn.close();
  return x;
}

String dailylogger = "logger";

void newlogname()
{
  dailylogger = ("log" + String(days()) + String(months()) + String(years()));
}

bool SQLCreateLoggerTable()
{
  int x;
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);
  if (conn.connectNonBlocking(sqlserverIP, sqlport, sqluser, sqlpassword) == RESULT_FAIL)
    return false;
  // Create Subtable for each founded device
  newlogname();
  String DBCreate_SQL = String("CREATE TABLE ") + default_database + "." + dailylogger + "(Sensor varchar(25),Wert varchar(8), lastupdate TIMESTAMP NOT NULL DEFAULT current_timestamp(), PRIMARY KEY (lastupdate));";
  ESP32_MYSQL_DISPLAY(DBCreate_SQL);
  x = query_mem.execute(DBCreate_SQL.c_str());
  // RexPrintf((char *) "\rSQL Logger Return %d LOGDB : %S",x,dailylogger);
  conn.close();
  return x;
}

void SQL_Select(rem_stat *remsi) // RUmpf
{
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);
  conn.connectNonBlocking(sqlserverIP, sqlport, sqluser, sqlpassword);
  String SELECT_SQL = String("SELECT Rexomat FROM ") + default_database + "." + default_table + " WHERE Ipaddr = '" + String(remsi->IP) + "'";
  // if(remsi->)
  // ESP32_MYSQL_DISPLAY(SELECT_SQL);
  if (conn.connected())
  {
    char execstr[128];
    if (1)
    {
      if (query_mem.execute(SELECT_SQL.c_str())) // First start , look if DB ENtry exist
      {
        column_names *cols = query_mem.get_columns();

        for (int f = 0; f < cols->num_fields; f++)
        {
          ESP32_MYSQL_DISPLAY0(cols->fields[f]->name);
          if (f < cols->num_fields - 1)
            ESP32_MYSQL_DISPLAY0(",");
        }
        ESP32_MYSQL_DISPLAY("\n--------------------");
        // Read the rows and print them
        row_values *row = NULL;
        do
        {
          row = query_mem.get_next_row();

          if (row != NULL)
          {
            for (int f = 0; f < cols->num_fields; f++)
            {
              ESP32_MYSQL_DISPLAY0(row->values[f]);
              if (f < cols->num_fields - 1)
              {
                ESP32_MYSQL_DISPLAY0(",");
              }
            }
            // Entry found, already exists
            ESP32_MYSQL_DISPLAY();
          }
        } while (row != NULL);
      }
    }

    conn.close();
  }
}

bool SQL_CreateCheckNewStation(rem_stat *remsi)
{
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);
  conn.connectNonBlocking(sqlserverIP, sqlport, sqluser, sqlpassword);
  if (conn.connected())
  {
    // String SQLINSDATA = "INSERT INTO ESPDATA.rexomaten (Rexomat,Ipaddr,Configbits,ExtConfigbits,lastupdate) VALUES (\"" + String(remsi->stname) + "\",\"" + String(remsi->IP) +"\",\"" +remsi->rem_station_config +"\",\"" + remsi->rem_ext_station_config +"\",SYSDATE()) ON DUPLICATE KEY UPDATE Configbits=\"" + remsi->rem_station_config + "\", ExtConfigbits=\"" + remsi->rem_ext_station_config + "\", lastupdate=SYSDATE();";
    String SQLINSDATA = "INSERT INTO ESPDATA.rexomaten (Rexomat,Ipaddr,Configbits,ExtConfigbits,lastupdate) VALUES (\"" + String(remsi->stname) + "\",\"" + String(remsi->IP) + "\"," + remsi->rem_station_config + "," + remsi->rem_ext_station_config + ",SYSDATE()) ON DUPLICATE KEY UPDATE Configbits=" + remsi->rem_station_config + ", ExtConfigbits=" + remsi->rem_ext_station_config + ", lastupdate=SYSDATE();";

    // ESP32_MYSQL_DISPLAY(SQLINSDATA);
    if (!query_mem.execute(SQLINSDATA.c_str()))
    {
      // ESP32_MYSQL_DISPLAY("SQL error");
      conn.close();
      return false;
    }
    else
    {
      // ESP32_MYSQL_DISPLAY("Data Inserted.");
    }
    conn.close();
    if (!remsi->get_stat(SQLENTRY_IS_FOUND))
    {
      SQLcreateTable(remsi);
      remsi->set_stat(SQLENTRY_IS_FOUND);
    }
    return true;
  }
  else
  {
    ESP32_MYSQL_DISPLAY("Disconnected from Server. Can't insert.");
    return false;
  }
  return true;
}

bool SQL_SensorData(char *stname, char *IP, char *devicename, char *wert, int updateonly)
{
  int x;
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);
  conn.connectNonBlocking(sqlserverIP, sqlport, sqluser, sqlpassword);
  // Insert & Update in Once
  String SQLINSDATA = "INSERT INTO " + String(default_database) + "." + stname + " (Sensor,Wert,lastupdate) VALUES (\"" + devicename + "\",\"" + wert + "\",SYSDATE()) ON DUPLICATE KEY UPDATE Wert=\"" + wert + "\", lastupdate=SYSDATE();";
  // ESP32_MYSQL_DISPLAY(SQLINSDATA.c_str());
  x = query_mem.execute(SQLINSDATA.c_str());
  // RexPrintf((char *) "\rSQL Data Return %d ",x);
  conn.close();
  return x;
}

bool SQL_Logger(char *stname, char *devicename, char *wert)
{
  int x;
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);
  conn.connectNonBlocking(sqlserverIP, sqlport, sqluser, sqlpassword);
  // UPDATE ESPDATA.rexomaten SET lastupdate=SYSDATE() WHERE Ipaddr = \"%s\";",remsi->IP);
  String SQLINSDATA = "INSERT INTO " + String(default_database) + "." + dailylogger + " (Sensor,Wert,lastupdate) VALUES (\"" + stname + "-" + devicename + "\",\"" + wert + "\",SYSDATE());";
  // ESP32_MYSQL_DISPLAY(SQLINSDATA.c_str());
  x = query_mem.execute(SQLINSDATA.c_str());
  // RexPrintf((char *) "\rSQL Logger Return %d ",x);
  conn.close();
  return x;
}

void SQL_InsertRemoteData(rem_stat *remsi, werte *remwert)
{
  bool foundy = 0;
  werte *messi;

  rem_stat *remmis = find_rem_stat(remsi);
  if (remsi == NULL)
    return;

  messi = remmis->messung;
  if (messi != NULL)
    while (messi->prev != NULL)
      messi = messi->prev;
  if (messi == NULL)
  {
    SQL_SensorData(remsi->stname, remsi->IP, remwert->devicename, remwert->wert);

    bitSet(remwert->intern_status, SQLENTRY_IS_FOUND);
  }
  else
  { // suche
    do
    {
      //           RexPrintf((char *) " Device %s exist",messi->devicename);
      if (!strcmp(messi->devicename, remwert->devicename)) // found
      {
        SQL_SensorData(remmis->stname, remmis->IP, remwert->devicename, remwert->wert, 1);
        return;
      }
      if (messi->next != NULL)
        messi = messi->next;
      else
        foundy = 2;
    } while (!foundy);
  }
}

void sqlloop()
{
  return;
}

void sqlsetup()
{

  ESP32_MYSQL_DISPLAY3("Connecting to SQL Server @", sqlserverIP, ", Port =", sqlport);
  ESP32_MYSQL_DISPLAY5("User =", sqluser, ", PW =", sqlpassword, ", DB =", default_database);
  SQLcreateRexomaten(); // Standard Datenbank erstellen
  SQLCreateLoggerTable();
  RexPrintf((char *) "\nMYSQL started");
}
#endif