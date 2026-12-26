#ifndef __CHART_H__
#define __CHART_H__

#include <STC89C5xRC.H>

#define ON 0
#define OFF 1

#define END_CHART 0

#define JUDGELINE_OFFSET 12

//typedef unsigned char chart_data_t[];
//typedef unsigned char code *chart_ptr_p;  // Necessary
typedef unsigned long chart_ptr_p;

extern code chart_ptr_p chart_list[];
extern chart_ptr_p current_chart;

extern unsigned char chart_buffer[8];

void chart_tick();
void chart_init();

#endif