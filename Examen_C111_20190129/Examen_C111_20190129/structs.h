#pragma once


typedef struct {

	char permission[10];
	char address_source[9];
	char address_ip[20];
	char protocol[5];


}rules;


typedef struct {

	char ip_sursa[20];
	char ip_destinatie[20];
	char protocol[5];
	char nume_fisier[20];

}network_traffic;