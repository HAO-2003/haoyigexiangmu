#include "user_management.h"

#include <assert.h>
#include <stdio.h>

static void testCardTypeMenuMapping(void) {
    CardType type = YEARLY_CARD;

    assert(cardTypeFromMenuChoice(1, &type));
    assert(type == TIME_CARD);
    assert(cardTypeFromMenuChoice(2, &type));
    assert(type == MONTHLY_CARD);
    assert(cardTypeFromMenuChoice(3, &type));
    assert(type == YEARLY_CARD);

    assert(!cardTypeFromMenuChoice(0, &type));
    assert(type == YEARLY_CARD);
    assert(!cardTypeFromMenuChoice(4, &type));
    assert(type == YEARLY_CARD);
    assert(!cardTypeFromMenuChoice(1, NULL));
}

int main(void) {
    testCardTypeMenuMapping();
    puts("all tests passed");
    return 0;
}
