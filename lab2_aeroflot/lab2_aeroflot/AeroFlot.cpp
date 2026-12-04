#include "AeroFlot.h"

#include <stdexcept>
#include <limits>

// std::string позволяет хранить строки произвольной длины. 
// Нам не придётся вручную выделять память под каждую строку.

AeroFlot::AeroFlot() : destination_("Unknown"), flightNumber_(0), aircraftType_("Unknown") {
    std::cout << "Constructor AeroFlot\n";
}
AeroFlot::AeroFlot(const std::string& destination, int flightNumber, const std::string& aircraftType) : destination_("Unknown"), flightNumber_(0), aircraftType_("Unknown") {
    setDestination(destination);
    setFlightNumber(flightNumber);
    setAircraftType(aircraftType);
    std::cout << "Constructor AeroFlot with param" << "for flight " << flightNumber_ << '\n';
}
AeroFlot::AeroFlot(const AeroFlot& other) : destination_(other.destination_), flightNumber_(other.flightNumber_), aircraftType_(other.aircraftType_) {
    std::cout << "Constructor AeroFlot Copy " << "for flight " << flightNumber_ << '\n';
}
AeroFlot::~AeroFlot() {
    std::cout << "Destructor AeroFlot " << flightNumber_ << " destroyed\n";
}

// get
std::string AeroFlot::getDestination() const {
    return destination_;
}
int AeroFlot::getFlightNumber() const {
    return flightNumber_;
}
std::string AeroFlot::getAircraftType() const {
    return aircraftType_;
}

// set
void AeroFlot::setDestination(const std::string& destination) {
    if (destination.empty()) {
        throw std::invalid_argument("Destination is empty.");
    }
    destination_ = destination;
}
void AeroFlot::setFlightNumber(int flightNumber) {
    if (flightNumber <= 0) {
        throw std::invalid_argument("Flight number <= 0");
    }
    flightNumber_ = flightNumber;
}
void AeroFlot::setAircraftType(const std::string& aircraftType) {
    if (aircraftType.empty()) {
        throw std::invalid_argument("Aircraft type is empty.");
    }

    aircraftType_ = aircraftType;
}

// вывод
std::ostream& operator<<(std::ostream& out, const AeroFlot& flight) {
    out << "Destination: " << flight.destination_ << " | Flight number: " << flight.flightNumber_ << " | Aircraft: " << flight.aircraftType_;
    return out;
}

// ввод
std::istream& operator>>(std::istream& in, AeroFlot& flight) {
    std::string destination;
    std::string aircraftType;
    int flightNumber;
    std::cout << "Enter destination: ";

    if (!std::getline(in >> std::ws, destination)) {
        return in;
    }
    std::cout << "Enter flight number: ";
    if (!(in >> flightNumber)) {
        return in;
    }

    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter aircraft type: ";
    if (!std::getline(in, aircraftType)) {
        return in;
    }

    flight.setDestination(destination);
    flight.setFlightNumber(flightNumber);
    flight.setAircraftType(aircraftType);

    return in;
}