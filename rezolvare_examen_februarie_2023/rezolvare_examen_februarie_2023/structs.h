#pragma once


typedef struct {

	int an;
	double stocks;
	double bonds;
	double cash;


}ev;


typedef struct {

	double invested_value;
	double portfolio_value;
	double randament;

	int stocks_percent;
	int bonds_percent;
	int cash_percent;

	char* nume_stud;

	ev* bursa;

}s;

typedef struct {

	int an;
	double stocks;
	double bonds; 
	double cash;
	char evaluare[5];

}ev_bursa_bin;