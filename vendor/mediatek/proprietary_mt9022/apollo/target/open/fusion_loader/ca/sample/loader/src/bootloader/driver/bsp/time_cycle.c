#include <stdio.h>

struct ctimeval {
	int ct_sec;
	int ct_min;
	int ct_hour;
	int ct_day;
	int ct_mon;
	int ct_year;
};

unsigned char mon_day[2][12] = {
//	 1   2   3   4   5   6   7   8   9   10  11  12
	{31, 28, 31, 30, 31, 30, 31, 31, 30, 31 ,30 ,31},
	{31, 29, 31, 30, 31, 30, 31, 31, 30, 31 ,30 ,31}
};

unsigned char judeg_year(unsigned int year)
{
	if (((year%4 == 0) && (year%100 != 0)) || (year%400 == 0))
		return 1;
	else
		return 0;
}

unsigned int get_years(unsigned int days,unsigned int *remain_days)
{
	unsigned int year = 1970;
	unsigned int i = 0;

	while(1) {
		if (judeg_year(year)) {
			if(days >= 366){
				year ++;
				days -= 366;
			}
			else {
				*remain_days = days;
				return year;
			}
		}
		else {
			if(days >= 365){
				year ++;
				days -= 365;
			}
			else {
				*remain_days = days;
				return year;
			}
		}
	}
}


int get_mounth(int years, int days, int *remain_day)
{
	int i;
	int sum_day = 0;

	int j = judeg_year(years);

	for(i = 0; i < 12; i ++){
		sum_day += mon_day[j][i];
		if (sum_day >= days){
			*remain_day = days + mon_day[j][i] - sum_day;
			return i + 1;
		}
	}
	//not execute here
	return i + 1;
}

int get_days(unsigned int sec,unsigned int *remain_sec)
{
	int day;

	sec += 8 * 3600;

	day = sec / (24 * 3600);

	*remain_sec = sec - day * 24 * 3600;

	return (day + 1);
}

int get_hours(unsigned int sec,unsigned int *remain_sec)
{
	int hours;

	hours = (sec / 3600) % 24;

	*remain_sec = sec - hours * 3600;

	return hours;
}

int get_minutes(unsigned int sec, unsigned int *remain_sec)
{
	int minutes;

	minutes = (sec / 60) % 60;

	*remain_sec	= sec - minutes * 60;

	return minutes;
}

int times_cycle(unsigned int sec, struct ctimeval *timeval)
{
	int day,remain_sec,remain_day;

	day = get_days(sec, &remain_sec);

	timeval->ct_hour = get_hours(remain_sec, &remain_sec);
	timeval->ct_min   = get_minutes(remain_sec, &remain_sec);
	timeval->ct_sec   = remain_sec % 60;

	timeval->ct_year = get_years(day, &remain_day);
	timeval->ct_mon = get_mounth(timeval->ct_year, remain_day, &remain_day);
	timeval->ct_day = remain_day;

	return 0;
}
