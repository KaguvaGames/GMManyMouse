if (party != undefined) party.draw();
else
{
    draw_clear(DEMO_BACK);
    if (variable_global_exists("gt_state"))
    {
        var _t = global.gt_state, _k = array_length(_t.lines);
        demo_text(24, 20, $"GMManyMouse autotest: {_t.passed} passed, {_t.failed} failed" + (_t.done ? "" : ", testing " + _t.part), _t.failed == 0 ? DEMO_GOOD : DEMO_BAD, 1.6);
        for (var _i = max(0, _k - 28); _i < _k; _i++) demo_text(24, 60 + (_i - max(0, _k - 28)) * 22, _t.lines[_i]);
    }
}
if (shot != "")
{
    if (os_browser == browser_not_a_browser) screen_save(game_save_id + $"gmmanymouse_autotest_{shot}.png");
    shot = "";
}
