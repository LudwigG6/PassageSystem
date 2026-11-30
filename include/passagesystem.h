#ifndef PASSAGESYSTEM_H
#define PASSAGESYSTEM_H

#include <string>

struct Passage {
	int kortnummer{};
	std::string behörighet;
	std::string registreringsdatum;
};

#endif // PASSAGESYSTEM_H