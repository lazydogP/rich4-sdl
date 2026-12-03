#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "app/shop_flow.h"

int main(void)
{
    GameSession session;
    memset(&session, 0, sizeof(session));
    session.state.player_count = 1;
    session.presentation.shop_visit.active = 1;
    session.presentation.shop_visit.phase = RICH4_SHOP_ACTIVE;
    session.presentation.shop_visit.mode = 0;
    session.presentation.shop_visit.card_count = 1;
    session.presentation.shop_visit.card_merchandise[0] = 0;
    rich4_shop_mark_music_started(&session);
    assert(session.presentation.shop_visit.music_started == 1);
    assert(rich4_shop_message_big5(0) != 0);
    assert(rich4_shop_message_big5(11) == 0);
    assert(rich4_shop_hit(&session, 20, 85) == 0);
    assert(rich4_shop_hit(&session, 550, 20) == RICH4_SHOP_HIT_TAB);
    assert(rich4_shop_hit(&session, 560, 250) == RICH4_SHOP_HIT_EXIT);
    assert(rich4_shop_pointer_down(&session, 550, 20, 100, NULL));
    assert(session.presentation.shop_visit.pressed == RICH4_SHOP_HIT_TAB);
    rich4_shop_pointer_up(&session, RICH4_SHOP_HIT_TAB, 550, 20, 100, NULL);
    assert(session.presentation.shop_visit.pressed == RICH4_SHOP_HIT_NONE);
    assert(session.presentation.shop_visit.mode == 1);
    session.presentation.shop_visit.phase = RICH4_SHOP_ACTIVE;
    session.presentation.shop_visit.mode = 1;
    session.presentation.shop_visit.tool_merchandise[0] = 1;
    assert(rich4_shop_hit(&session, 20, 85) == 0);
    GameShopPresentationState *shop = &session.presentation.shop_visit;
    uint32_t first = UINT32_MAX - 75;
    shop->phase = RICH4_SHOP_SLIDE_IN;
    shop->left_x = -222;
    shop->inventory_x = 640;
    shop->left_velocity = 40;
    shop->inventory_velocity = 80;
    shop->next_tick = first;
    assert(rich4_shop_update(&session, first + 115, 0, NULL));
    assert(shop->left_x == -111 && shop->inventory_x == 421);
    assert(shop->next_tick == first + 150);
    assert(rich4_shop_update(&session, first + 349, 0, NULL));
    assert(shop->phase == RICH4_SHOP_SLIDE_IN && shop->left_x == -5);
    assert(rich4_shop_update(&session, first + 350, 0, NULL));
    assert(shop->left_x == 5 && shop->inventory_x == 227 && shop->phase == RICH4_SHOP_PROMPT);
    puts("app shop flow: ok");
    return 0;
}
