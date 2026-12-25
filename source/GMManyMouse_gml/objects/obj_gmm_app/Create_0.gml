/// The demo's controller: the party page, or the autotest
draw_set_font(-1);
draw_set_circle_precision(32);
display_set_gui_size(DEMO_W, DEMO_H);
if (os_browser == browser_not_a_browser && os_type != os_android && os_type != os_ios) window_set_size(DEMO_W, DEMO_H);
randomise();

// Unattended run: GMMANYMOUSE_AUTOTEST=1 or the argument -autotest. The tests, a picture of the party with made-up devices,
// the log file (gmmanymouse_autotest_log.txt in the save folder), and the game ends
autotest = DEMO_AUTOTEST || (os_browser == browser_not_a_browser && environment_get_variable("GMMANYMOUSE_AUTOTEST") != "");
for (var _i = 0; _i <= parameter_count(); _i++) if (string_pos("autotest", parameter_string(_i)) > 0) autotest = true;
frames = 0;
party = undefined;
shot = "";

write_log = function(_text)
{
    if (os_browser != browser_not_a_browser) return;
    var _f = file_text_open_write("gmmanymouse_autotest_log.txt");
    file_text_write_string(_f, _text);
    file_text_close(_f);
};
if (autotest)
{
    exception_unhandled_handler(function(_e)
    {
        show_debug_message($"GMM: exception {_e.longMessage}");
        manymouse_shutdown(); // the system cursor
        var _text = "";
        if (variable_global_exists("gt_state")) for (var _i = 0; _i < array_length(global.gt_state.lines); _i++) _text += global.gt_state.lines[_i] + "\n";
        write_log($"{_text}{_e.longMessage}\nRESULT=FAIL\n");
        return 1;
    });
    gt_start();
}
else
{
    party = new DemoParty();
    party.start();
}
