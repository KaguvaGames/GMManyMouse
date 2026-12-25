if (!autotest) { if (party != undefined) party.step(); exit; } // after the autotest on phones, where game_end does not end the game
if (frames == 0 && !global.gt_state.done) { gt_step(); exit; }
// after the tests: the party with made-up devices for a picture, then the log, and the end
frames++;
if (frames == 1)
{
    party = new DemoParty();
    party.start();
    // the window may be behind others when started by a script: the picture is taken as if it were in front
    if (manymouse_is_running()) { manymouse_test_focus(1); party.add_fake(ManyMouseKind.Mouse); party.add_fake(ManyMouseKind.Mouse); party.add_fake(ManyMouseKind.Keyboard); party.add_fake(ManyMouseKind.Keyboard); }
}
if (party != undefined) party.step();
if (frames == 240) shot = "party";
if (frames < 250) exit;
party.clean();
party = undefined;
var _t = global.gt_state, _text = $"{manymouse_get_version()}, on os {os_type}\n", _result = _t.failed == 0 && _t.passed >= (gt_running() ? 150 : (manymouse_is_supported() ? 30 : 5)) ? "PASS" : "FAIL";
for (var _i = 0; _i < array_length(_t.lines); _i++) _text += _t.lines[_i] + "\n";
write_log(_text + $"{_t.passed} passed, {_t.failed} failed, {_t.skipped} not checked\nRESULT={_result}\n");
show_debug_message($"GMM: {_t.passed} passed, {_t.failed} failed, {_t.skipped} not checked RESULT={_result}");
autotest = false;
game_end();
