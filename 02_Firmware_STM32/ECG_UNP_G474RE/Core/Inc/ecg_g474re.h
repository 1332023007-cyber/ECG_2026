#ifndef ECG_G474RE_H
#define ECG_G474RE_H

/* NUCLEO-G474RE. Prueba de banco con ECG sintetico de 75 lpm.
 * Este archivo reune las tablas, el filtro y la prueba. No requiere otros
 * archivos de ECG. Se incluye desde main.c, despues de main.h (HAL G4).
 * No usar con personas. Desconectar la PCB y los electrodos.
 *
 * Agregar dentro de USER CODE BEGIN Includes:
 *   #include "ecg_g474re.h"
 * Agregar dentro de USER CODE BEGIN 2 tras los MX_..._Init():
 *   if (ecg_banco(&hadc1, &hdac1, &hlpuart1, 0) != 0) {
 *       Error_Handler();
 *   }
 * Dejar los demas bloques de CubeMX sin cambios. La funcion sigue ejecutandose
 * salvo error. Guardar el retorno en una variable volatile si se desea depurar.
 *
 * Solo para el lazo de banco. Con la placa apagada intercalar 1 kohm entre
 * A2 (PA4, DAC1_OUT1, bufer activo) y A0 (PA0, ADC1_IN1, single-ended).
 * DAC sin trigger. ADC de 12 bits, alineado a la derecha, disparo por software,
 * conversion simple. Tick de HAL de 1 ms. Un dato cada 2 ms nominales.
 * LPUART1 por ST-LINK a 230400 8N1. CSV sin cabecera, un LF por muestra:
 * indice,adc_crudo,adc_filtrado,lpm. Un 0 en lpm indica lectura no disponible.
 * El ultimo argumento elige 0 para ECG limpio o 1 para interferencia de 60 Hz.
 * La senal esta escalada para el lazo de banco. No aplicarla a las entradas
 * de la PCB. Este codigo no valida el aislamiento ni la seguridad electrica.
 */


#include <stdint.h>
/* Un periodo de 0.800 s. Codigos de 12 bits para Vref nominal de 3.3 V.
   Fuente sintetica del proyecto remuestreada a 500 Hz, escalada x1000 y desplazada 1 V. */
static const uint16_t ecg_limpia[400] = {
  1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,
  1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,
  1241,1241,1241,1241,1241,1241,1242,1242,1242,1242,1243,1243,1244,1245,1246,1247,
  1248,1250,1252,1254,1256,1259,1263,1267,1271,1276,1281,1286,1292,1299,1306,1313,
  1320,1327,1335,1342,1350,1357,1363,1369,1375,1380,1384,1387,1389,1390,1390,1389,
  1387,1384,1380,1375,1369,1363,1357,1350,1342,1335,1327,1320,1313,1306,1299,1292,
  1286,1281,1276,1271,1267,1263,1259,1256,1254,1252,1250,1248,1247,1246,1245,1244,
  1243,1243,1242,1242,1242,1242,1241,1241,1241,1241,1241,1241,1240,1240,1238,1235,
  1230,1222,1209,1192,1170,1146,1121,1102,1092,1098,1126,1178,1256,1360,1487,1634,
  1795,1961,2121,2264,2377,2449,2471,2442,2364,2244,2094,1927,1755,1589,1438,1306,
  1196,1108,1042,996,969,958,962,976,1000,1029,1061,1093,1124,1151,1175,1194,
  1208,1220,1228,1233,1237,1239,1241,1242,1243,1244,1244,1245,1245,1246,1246,1247,
  1248,1248,1249,1250,1251,1252,1253,1255,1256,1258,1259,1261,1263,1265,1267,1270,
  1272,1275,1278,1281,1284,1288,1292,1296,1300,1304,1309,1314,1319,1324,1329,1335,
  1341,1347,1354,1360,1367,1374,1381,1389,1396,1404,1412,1419,1427,1435,1444,1452,
  1460,1468,1476,1484,1492,1499,1507,1514,1521,1528,1535,1541,1548,1553,1559,1564,
  1568,1572,1576,1579,1582,1584,1586,1587,1588,1588,1588,1587,1586,1584,1582,1579,
  1576,1572,1568,1564,1559,1553,1548,1541,1535,1528,1521,1514,1507,1499,1492,1484,
  1476,1468,1460,1452,1444,1435,1427,1419,1412,1404,1396,1389,1381,1374,1367,1360,
  1354,1347,1341,1335,1329,1324,1319,1314,1309,1304,1300,1296,1292,1288,1284,1281,
  1278,1275,1272,1270,1267,1265,1263,1261,1259,1258,1256,1255,1253,1252,1251,1250,
  1249,1248,1248,1247,1246,1246,1245,1245,1244,1244,1244,1243,1243,1243,1243,1242,
  1242,1242,1242,1242,1242,1242,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,
  1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,
  1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,1241,
};
static const uint16_t ecg_ruido[400] = {
  1241,1411,1489,1432,1272,1095,997,1031,1179,1360,1477,1465,1332,1150,1016,1005,
  1121,1303,1450,1485,1387,1210,1050,993,1071,1241,1411,1489,1432,1272,1095,997,
  1031,1179,1361,1477,1466,1333,1150,1017,1006,1123,1305,1453,1488,1391,1215,1056,
  1000,1080,1252,1424,1504,1451,1294,1121,1027,1066,1219,1406,1528,1523,1397,1221,
  1095,1091,1215,1404,1559,1601,1509,1338,1184,1132,1214,1387,1559,1637,1581,1420,
  1241,1140,1170,1313,1489,1599,1581,1441,1251,1110,1091,1200,1374,1515,1543,1438,
  1255,1089,1028,1101,1267,1433,1507,1448,1285,1106,1006,1039,1185,1365,1481,1468,
  1335,1151,1018,1006,1122,1303,1451,1485,1387,1210,1050,993,1070,1240,1408,1483,
  1421,1253,1063,948,961,1084,1241,1338,1317,1190,1035,953,1020,1240,1549,1844,
  2039,2107,2090,2073,2129,2279,2471,2612,2611,2435,2125,1781,1511,1380,1376,1425,
  1432,1333,1133,905,745,722,842,1038,1209,1273,1207,1062,933,904,1005,1194,
  1378,1467,1419,1264,1091,996,1032,1181,1363,1480,1469,1336,1154,1021,1010,1127,
  1309,1458,1493,1396,1220,1061,1006,1085,1256,1428,1507,1452,1294,1119,1024,1060,
  1211,1395,1514,1506,1376,1197,1067,1060,1180,1366,1518,1557,1464,1293,1138,1087,
  1171,1347,1524,1608,1558,1405,1235,1145,1187,1342,1531,1656,1652,1527,1352,1227,
  1224,1348,1538,1693,1735,1645,1476,1323,1274,1359,1535,1711,1795,1744,1590,1418,
  1324,1363,1514,1699,1818,1809,1677,1496,1364,1352,1469,1649,1796,1828,1728,1548,
  1385,1325,1398,1564,1729,1801,1739,1573,1389,1285,1312,1453,1627,1735,1716,1575,
  1384,1243,1224,1332,1505,1645,1671,1565,1380,1213,1148,1219,1381,1544,1615,1552,
  1385,1201,1097,1126,1268,1443,1555,1538,1400,1213,1075,1060,1172,1350,1494,1525,
  1424,1244,1081,1022,1097,1265,1433,1509,1451,1289,1110,1011,1044,1191,1371,1486,
  1474,1340,1156,1022,1010,1126,1307,1454,1488,1390,1213,1052,995,1073,1243,1412,
  1490,1433,1273,1096,998,1032,1180,1361,1477,1466,1333,1150,1017,1005,1122,1303,
  1451,1485,1387,1210,1050,993,1071,1241,1411,1489,1432,1272,1095,997,1031,1179,
  1360,1477,1465,1332,1150,1016,1005,1121,1303,1450,1485,1387,1210,1050,993,1071,
};

/* Filtro IIR de rechazo a 60 Hz. Solo para 500 muestras por segundo.
   Usar un estado independiente por canal, inicializado a cero.
   Entrada y salida en las mismas unidades, p. ej. voltios.
   El primer valor inicializa la componente continua. No reiniciar por bloque. */
typedef struct { float dc,z1,z2; int listo; } ECGNotch;
static inline float ecg_notch_paso(ECGNotch *s, float x) {
    const float b0=0.98758893809f, b1=-1.43984270531f, b2=0.98758893809f;
    const float a1=-1.43984270531f, a2=0.97517787618f;
    if (!s->listo) { s->dc=x; s->listo=1; }
    x -= s->dc;
    const float y=b0*x+s->z1;
    s->z1=b1*x-a1*y+s->z2;
    s->z2=b2*x-a2*y;
    return y+s->dc;
}

typedef struct {
    ECGNotch iir;
    float min,max,alto,bajo;
    uint32_t ultimo;
    unsigned bloque,armado,hay_pico,lpm,valido;
} ECGMedida;
static unsigned ecg_mide(ECGMedida *s,uint32_t n,unsigned muestra) {
    float y=ecg_notch_paso(&s->iir,(float)muestra);
    /* Detector educativo para los pulsos sinteticos positivos de este ensayo.
       Umbrales adaptados al rango del segundo anterior, con histeresis. */
    if(!s->bloque) {s->min=y; s->max=y;}
    if(y<s->min) s->min=y;
    if(y>s->max) s->max=y;
    if(s->valido) {
        if(y<s->bajo) s->armado=1;
        if(s->armado && y>s->alto) {
            s->armado=0;
            uint32_t rr=n-s->ultimo;
            if(!s->hay_pico || rr>=150u) {
                s->lpm=(s->hay_pico && rr<=1000u)? (30000u+rr/2u)/rr : 0u;
                s->ultimo=n;
                s->hay_pico=1;
            }
        }
    }
    if(++s->bloque==500u) {
        float d=s->max-s->min;
        s->bloque=0;
        s->valido=(d>30.0f);
        s->alto=s->min+0.67f*d;
        s->bajo=s->min+0.47f*d;
        if(!s->valido) s->lpm=s->armado=s->hay_pico=0;
    }
    if(s->hay_pico && (n-s->ultimo)>1000u) s->lpm=s->hay_pico=0;
    return y<=0.0f?0u : y>=4095.0f?4095u : (unsigned)(y+0.5f);
}
static char *ecg_uint(char *p,uint32_t k,char fin) {
    char a[10]; unsigned j=0;
    do {a[j++]=(char)('0'+k%10u);k/=10u;} while(k);
    while(j) *p++=a[--j];
    *p++=fin;
    return p;
}
/* En caso de fallo se interrumpe la transmision y se devuelve un codigo.
   1: calibracion, 2: arranque DAC, 3: plazo de 2 ms excedido,
   4: lectura ADC, 5: actualizacion DAC, 6: envio LPUART1. */
static int ecg_banco(ADC_HandleTypeDef *adc, DAC_HandleTypeDef *dac,
                     UART_HandleTypeDef *uart,unsigned ruido) {
    const uint16_t *tabla=ruido?ecg_ruido:ecg_limpia;
    ECGMedida s={0};
    uint32_t n=0;
    if(HAL_ADCEx_Calibration_Start(adc,ADC_SINGLE_ENDED)!=HAL_OK) return 1;
    if(HAL_DAC_SetValue(dac,DAC_CHANNEL_1,DAC_ALIGN_12B_R,tabla[0])!=HAL_OK ||
       HAL_DAC_Start(dac,DAC_CHANNEL_1)!=HAL_OK) return 2;
    HAL_Delay(5);
    uint32_t plazo=HAL_GetTick()+2u;
    for(;;) {
        uint32_t ms;
        do {ms=HAL_GetTick();} while((int32_t)(ms-plazo)<0);
        if(ms!=plazo) return 3; /* se perdio el instante de captura */
        plazo+=2u;
        if(HAL_ADC_Start(adc)!=HAL_OK ||
           HAL_ADC_PollForConversion(adc,2u)!=HAL_OK) return 4;
        unsigned x=(unsigned)HAL_ADC_GetValue(adc);
        if(HAL_DAC_SetValue(dac,DAC_CHANNEL_1,DAC_ALIGN_12B_R,tabla[(n+1u)%400u])!=HAL_OK)
            return 5;
        unsigned y=ecg_mide(&s,n,x);
        char msg[32], *p=msg;
        p=ecg_uint(p,n,','); p=ecg_uint(p,x,',');
        p=ecg_uint(p,y,','); p=ecg_uint(p,s.lpm,'\n');
        if(HAL_UART_Transmit(uart,(uint8_t*)msg,(uint16_t)(p-msg),10u)!=HAL_OK) return 6;
        n++;
    }
}

#endif /* ECG_G474RE_H */
