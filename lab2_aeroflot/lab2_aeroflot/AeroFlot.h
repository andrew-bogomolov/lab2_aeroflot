#ifndef AERO_FLOT_H
#define AERO_FLOT_H

#include <string>
#include <iostream>

class AeroFlot {
private:
    std::string destination_;
    int flightNumber_;
    std::string aircraftType_;
    // std - пространство имЄн

public:
    AeroFlot();
    AeroFlot(const std::string& destination, int flightNumber, const std::string& aircraftType);
    AeroFlot(const AeroFlot& other);
    ~AeroFlot();

    std::string getDestination() const;
    int getFlightNumber() const;
    std::string getAircraftType() const;

    void setDestination(const std::string& destination);
    void setFlightNumber(int flightNumber);
    void setAircraftType(const std::string& aircraftType);
    // get возвращает номер рейса
    // set измен€ет номер рейса
    // const - метод не измен€ет состо€ние объекта

    friend std::ostream& operator<<(std::ostream& out, const AeroFlot& flight);
    friend std::istream& operator>>(std::istream& in, AeroFlot& flight);
    // friend позвол€ет обращатьс€ к закрытым пол€м класса.
};

#endif