#ifndef MEASURE_H
#define MEASURE_H

#include <stdio.h>
#include <stm32f10x.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#include "COMMAND_DECODE.h"

void transient(Measure_Param *param); //Transient Messung
void IDVG(Measure_Param *param); // IDVG Messung
void stress(Measure_Param *param); // Stressen Messung
void wait_temp_equi(Measure_Param *param); // Temp Messung
void MSM(Measure_Param *param); //Measure-Stress-Measure

#endif	
