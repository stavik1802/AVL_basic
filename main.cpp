#include "Olympicsa1.h"

int main() {
    Olympics ol;
    ol.add_country(1, 3);
    ol.add_team(10, 1, Sport::BASKETBALL);
    ol.add_contestant(100, 1, Sport::BASKETBALL, 50);
    ol.add_contestant_to_team(10, 100);
    (void)ol.get_team_strength(10).ans();
    (void)ol.get_medals(1).ans();
    return 0;
}


