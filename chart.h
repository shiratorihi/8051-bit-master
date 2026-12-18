#ifndef __CHART_H__
#define __CHART_H__
#endif

#include <STC89C5xRC.H>

#define ON 0
#define OFF 1

typedef unsigned int chart_data_t;
typedef chart_data_t code *chart_ptr_p;

extern code chart_ptr_p chart_list[];
extern chart_ptr_p current_chart;

void chart_tick();
void chart_tick_simplified();
void chart_init();