#include <iostream>

#include "Field.h"

int main() {

    Field field(8, 8, 8, false);

    field.clickOn(0, 'a');


    std::cout << field;


}
