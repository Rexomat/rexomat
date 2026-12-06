Achtung , es werden verschiedene Builds benutzt 
1.) Wenn LVGL TFT beutzt wird ( MIPI Displays) den lvgl:mipi Ordner nach src kopieren. Zusatzlich die Audio / USb Libs aus der LibP4 nach Lib kopieren ( Libs in diesem Build nicht enthalten!!)
2.) Wenn kein MIPI benutzt wird , diese Orner entsprechend wieder löschen . ACHTUNG : Bei Änderungen im MIPI u.a Ordern diese immer erst synchronisieren/Überschreiben in dem src_P4_MipisDSI/lipP4 Ordner( gilt nur bei MIPI Builds , Libs fehlen hier)
3.) Hauptmodul konfiguration in rex.h , Dort wird das Basis-Modul definiert und einige Settings dazu, die nicht immer zwingend sind
4.) station_config.h -> dort werden weitere Einstellungen getroffen , meist äbhänging von gewählter Basis in rex.h
