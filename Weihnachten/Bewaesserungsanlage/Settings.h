#pragma once

struct Einstellungen {
  // Array für 3 Pflanzen (statt nur 'int zielFeuchte')
  int zielFeuchte[3] = {40, 40, 40}; 
  
  int lichtStart = 8;
  int lichtEnde = 20;
  int grenzwertLuft = 70; // Standard: Ab 70% ist es zu feucht
};