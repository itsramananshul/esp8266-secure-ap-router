#pragma once
#include <Arduino.h>

static const char INDEX_HTML[] PROGMEM = R"HTMLPAGE(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP8266 Router</title>
<style>
:root{
  --bg:#eeeeee; --panel:#ffffff; --ink:#111111; --ink2:#4a4a4a; --dim:#8a8a8a;
  --line:#dcdcdc; --line2:#efefef; --hi:#111111; --hitext:#ffffff; --soft:#f7f7f7;
}
*{box-sizing:border-box}
html,body{margin:0;padding:0}
body{background:var(--bg);color:var(--ink);
  font:14px/1.55 "Segoe UI",system-ui,-apple-system,Roboto,Helvetica,Arial,sans-serif}
svg.i{width:17px;height:17px;stroke:currentColor;fill:none;stroke-width:1.7;
  stroke-linecap:round;stroke-linejoin:round;flex:none}

/* ---------- top bar ---------- */
.top{background:var(--panel);border-bottom:1px solid var(--line);
  display:flex;align-items:flex-end;gap:26px;padding:0 22px;height:64px}
.brand{display:flex;align-items:center;gap:9px;font-size:18px;font-weight:700;
  letter-spacing:-.3px;padding-bottom:16px;white-space:nowrap}
.brand svg{width:22px;height:22px;stroke-width:2}
.tabs{display:flex;gap:2px;margin-left:8px}
.tabs button{background:none;border:0;font:inherit;font-size:14.5px;color:var(--dim);
  padding:11px 22px;cursor:pointer;border-radius:5px 5px 0 0;position:relative;top:1px}
.tabs button:hover{color:var(--ink)}
.tabs button.on{background:var(--bg);color:var(--ink);font-weight:600;
  border:1px solid var(--line);border-bottom-color:var(--bg)}
.topright{margin-left:auto;display:flex;align-items:center;gap:6px;padding-bottom:13px}
.iconbtn{background:none;border:1px solid transparent;border-radius:5px;color:var(--ink2);
  display:flex;flex-direction:column;align-items:center;gap:2px;font-size:10.5px;
  padding:5px 9px;cursor:pointer}
.iconbtn:hover{border-color:var(--line);color:var(--ink)}
.menutoggle{display:none}

/* ---------- shell ---------- */
.shell{display:flex;align-items:flex-start;gap:18px;padding:18px 22px;
  max-width:1180px;margin:0 auto}
aside{width:212px;flex:none}
aside a{display:flex;align-items:center;gap:11px;background:var(--panel);
  border:1px solid var(--line);border-bottom:0;padding:13px 15px;color:var(--ink2);
  text-decoration:none;font-size:13.5px;cursor:pointer}
aside a:first-child{border-radius:5px 5px 0 0}
aside a:last-child{border-bottom:1px solid var(--line);border-radius:0 0 5px 5px}
aside a:hover{background:var(--soft);color:var(--ink)}
aside a.on{background:var(--hi);color:var(--hitext);border-color:var(--hi);font-weight:600}
main{flex:1;min-width:0}

/* ---------- cards ---------- */
.card{background:var(--panel);border:1px solid var(--line);border-radius:5px;
  margin-bottom:16px;overflow:hidden}
.card>h3{margin:0;display:flex;align-items:center;gap:9px;font-size:14px;font-weight:600;
  padding:13px 17px;border-bottom:1px solid var(--line);background:var(--soft)}
.card>h3 .meta{margin-left:auto;font-weight:400;font-size:12px;color:var(--dim)}
.body{padding:17px}
.cols{display:grid;grid-template-columns:1fr 1fr;gap:16px}
@media(max-width:900px){.cols{grid-template-columns:1fr}}

/* ---------- label:value rows (TP-Link style) ---------- */
.kv{display:grid;grid-template-columns:44% 56%;font-size:13.3px;padding:5px 0}
.kv dt{color:var(--ink2)}
.kv dd{margin:0;font-weight:600;word-break:break-all}
.kv dt:after{content:":"}

/* ---------- forms ---------- */
.field{margin-bottom:17px}
.field>label{display:block;font-size:13px;font-weight:600;margin-bottom:5px}
.field .exp{font-size:12.2px;color:var(--dim);margin:5px 0 0;line-height:1.5}
input[type=text],input[type=password],input[type=number],select{
  width:100%;max-width:340px;background:var(--panel);border:1px solid var(--line);
  color:var(--ink);border-radius:4px;padding:8px 10px;font:inherit;font-size:13.5px}
input:focus,select:focus{outline:0;border-color:var(--ink)}
input:disabled,select:disabled{background:var(--line2);color:var(--dim)}
input[type=range]{width:100%;max-width:340px;accent-color:var(--ink)}
.check{display:flex;align-items:flex-start;gap:9px;margin-bottom:15px}
.check input{width:16px;height:16px;margin-top:2px;accent-color:var(--ink);flex:none}
.check label{font-size:13.3px;font-weight:600}
.check .exp{margin-top:3px}
.two{display:grid;grid-template-columns:1fr 1fr;gap:0 18px}
@media(max-width:700px){.two{grid-template-columns:1fr}}

.btn{background:var(--hi);color:var(--hitext);border:1px solid var(--hi);border-radius:4px;
  padding:9px 20px;font:inherit;font-size:13.5px;font-weight:600;cursor:pointer}
.btn:hover{background:#000}
.btn.alt{background:var(--panel);color:var(--ink);border-color:var(--ink)}
.btn.alt:hover{background:var(--soft)}
.btn.sm{padding:6px 13px;font-size:12.5px}
.bar{border-top:1px solid var(--line);padding:14px 17px;background:var(--soft);
  display:flex;gap:9px;align-items:center;flex-wrap:wrap}

/* ---------- misc ---------- */
.pill{display:inline-flex;align-items:center;gap:6px;border:1px solid var(--ink);
  border-radius:20px;padding:2px 11px;font-size:11.5px;font-weight:600}
.pill.off{border-color:var(--dim);color:var(--dim)}
.pill i{width:7px;height:7px;border-radius:50%;background:var(--ink);display:block}
.pill.off i{background:none;border:1.5px solid var(--dim)}
.note{border:1px solid var(--line);border-left:4px solid var(--ink);background:var(--soft);
  padding:11px 14px;border-radius:0 4px 4px 0;font-size:12.8px;margin:14px 0;line-height:1.6}
.note b{font-weight:700}
table{width:100%;border-collapse:collapse;font-size:13px}
th,td{text-align:left;padding:9px 8px;border-bottom:1px solid var(--line2)}
th{color:var(--dim);font-size:11px;font-weight:600;text-transform:uppercase;letter-spacing:.5px}
tbody tr.pickable:hover{background:var(--soft);cursor:pointer}
.page{display:none}.page.on{display:block}
#toast{position:fixed;left:50%;bottom:24px;transform:translateX(-50%) translateY(100px);
  background:var(--ink);color:#fff;padding:12px 20px;border-radius:5px;font-size:13.3px;
  max-width:90vw;transition:transform .25s;z-index:60}
#toast.on{transform:translateX(-50%) translateY(0)}
progress{width:100%;max-width:340px;height:8px;margin-top:10px}

/* ---------- guide ---------- */
.guide h4{font-size:14px;margin:22px 0 7px}
.guide h4:first-child{margin-top:0}
.guide p{margin:0 0 11px;font-size:13.3px;color:var(--ink2);max-width:70ch}
.guide ol,.guide ul{margin:0 0 11px;padding-left:20px;font-size:13.3px;color:var(--ink2);max-width:70ch}
.guide li{margin-bottom:6px}
.guide code{background:var(--soft);border:1px solid var(--line);border-radius:3px;
  padding:1px 5px;font-size:12.3px;font-family:Consolas,monospace}
.steps{counter-reset:s;list-style:none;padding:0}
.steps li{counter-increment:s;position:relative;padding-left:34px;margin-bottom:13px}
.steps li:before{content:counter(s);position:absolute;left:0;top:0;width:23px;height:23px;
  border:1.5px solid var(--ink);border-radius:50%;display:flex;align-items:center;
  justify-content:center;font-size:12px;font-weight:700;color:var(--ink)}

/* ---------- wizard ---------- */
.wsteps{display:flex;border-bottom:1px solid var(--line)}
.wsteps div{flex:1;text-align:center;padding:13px 6px;font-size:12.5px;color:var(--dim);
  border-right:1px solid var(--line)}
.wsteps div:last-child{border-right:0}
.wsteps div.on{background:var(--hi);color:var(--hitext);font-weight:600}

@media(max-width:820px){
  .shell{flex-direction:column;padding:14px}
  aside{width:100%;display:none}
  aside.open{display:block}
  .menutoggle{display:flex}
  .tabs button{padding:11px 14px;font-size:13px}
  .brand span{display:none}
  .kv{grid-template-columns:1fr;padding:7px 0;border-bottom:1px solid var(--line2)}
  .kv dt{font-size:11.5px;text-transform:uppercase;letter-spacing:.4px}
}
</style>
</head>
<body>

<svg style="display:none">
<symbol id="ic-status" viewBox="0 0 24 24"><path d="M3 12h4l3 8 4-16 3 8h4"/></symbol>
<symbol id="ic-net" viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3a15 15 0 010 18 15 15 0 010-18"/></symbol>
<symbol id="ic-wifi" viewBox="0 0 24 24"><path d="M5 12.5a10 10 0 0114 0M8.5 16a5.5 5.5 0 017 0"/><circle cx="12" cy="19.5" r=".6" fill="currentColor"/></symbol>
<symbol id="ic-users" viewBox="0 0 24 24"><circle cx="9" cy="8" r="3.2"/><path d="M3 20c0-3.3 2.7-5.5 6-5.5s6 2.2 6 5.5"/><path d="M16 11.5a3 3 0 000-6M18 20c0-2.5-1-4.2-2.5-5"/></symbol>
<symbol id="ic-route" viewBox="0 0 24 24"><rect x="3" y="14" width="18" height="7" rx="1.5"/><path d="M7 14V9a2 2 0 012-2h6a2 2 0 012 2v5M12 3v4M6.5 17.5h.01M10 17.5h.01"/></symbol>
<symbol id="ic-cog" viewBox="0 0 24 24"><circle cx="12" cy="12" r="3.2"/><path d="M12 2v3M12 19v3M2 12h3M19 12h3M4.9 4.9l2.2 2.2M16.9 16.9l2.2 2.2M19.1 4.9l-2.2 2.2M7.1 16.9l-2.2 2.2"/></symbol>
<symbol id="ic-lock" viewBox="0 0 24 24"><rect x="4.5" y="10.5" width="15" height="10" rx="2"/><path d="M8 10.5V7a4 4 0 018 0v3.5"/></symbol>
<symbol id="ic-chip" viewBox="0 0 24 24"><rect x="7" y="7" width="10" height="10" rx="1.5"/><path d="M10 3v4M14 3v4M10 17v4M14 17v4M3 10h4M3 14h4M17 10h4M17 14h4"/></symbol>
<symbol id="ic-book" viewBox="0 0 24 24"><path d="M4 5.5A2.5 2.5 0 016.5 3H20v15H6.5A2.5 2.5 0 004 20.5z"/><path d="M4 20.5A2.5 2.5 0 016.5 18H20v3H6.5A2.5 2.5 0 014 20.5z"/></symbol>
<symbol id="ic-magic" viewBox="0 0 24 24"><path d="M15 4l1.2 2.8L19 8l-2.8 1.2L15 12l-1.2-2.8L11 8l2.8-1.2zM6 13l.8 1.9L8.7 15.7l-1.9.8L6 18.4l-.8-1.9L3.3 15.7l1.9-.8z"/><path d="M13 13l7 7"/></symbol>
<symbol id="ic-power" viewBox="0 0 24 24"><path d="M12 3v9M6.8 6.8a8 8 0 1010.4 0"/></symbol>
<symbol id="ic-globe" viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M3.5 9h17M3.5 15h17M12 3a14 14 0 000 18 14 14 0 000-18"/></symbol>
</svg>

<div class="top">
  <div class="brand"><svg class="i"><use href="#ic-route"/></svg><span>ESP8266 Router</span></div>
  <div class="tabs">
    <button data-g="quick">Quick Setup</button>
    <button data-g="basic">Basic</button>
    <button class="on" data-g="advanced">Advanced</button>
  </div>
  <div class="topright">
    <button class="iconbtn menutoggle" onclick="document.querySelector('aside').classList.toggle('open')">
      <svg class="i"><use href="#ic-net"/></svg>Menu</button>
    <button class="iconbtn" onclick="act('reboot','Reboot the module now? It will be back in about 10 seconds.')">
      <svg class="i"><use href="#ic-power"/></svg>Reboot</button>
  </div>
</div>

<div class="shell">
<aside id="side"></aside>
<main>

<!-- ===================== QUICK SETUP ===================== -->
<section class="page" id="p-quick">
  <div class="card">
    <h3><svg class="i"><use href="#ic-magic"/></svg>Quick Setup</h3>
    <div class="wsteps">
      <div class="on" id="ws1">1. Pick the network to share</div>
      <div id="ws2">2. Name your own network</div>
      <div id="ws3">3. Apply</div>
    </div>

    <div class="body" id="qs1">
      <p class="exp" style="margin-top:0;color:var(--dim);font-size:12.8px">
        Choose the existing Wi-Fi that this module should join and pass along. This is the
        module's source of internet &mdash; the equivalent of plugging a cable into a router.</p>
      <button class="btn alt sm" onclick="scan()">Scan for networks</button>
      <table style="margin-top:13px"><thead><tr><th>Network name</th><th>Signal</th><th>Ch</th><th>Security</th></tr></thead>
      <tbody id="qsscan"><tr><td colspan="4" style="color:var(--dim)">Press Scan to look for nearby networks.</td></tr></tbody></table>
      <div class="field" style="margin-top:17px">
        <label>Selected network</label>
        <input type="text" id="qsSsid" placeholder="tap a row above, or type it">
      </div>
      <div class="field">
        <label>Its password</label>
        <input type="text" id="qsPass" placeholder="leave empty if the network is open">
        <p class="exp">This is the password of the <b>existing</b> network, not the one you are creating.</p>
      </div>
      <button class="btn" onclick="qsNext(2)">Next</button>
    </div>

    <div class="body" id="qs2" style="display:none">
      <p class="exp" style="margin-top:0;color:var(--dim);font-size:12.8px">
        Now name the private network this module will broadcast. Your phone and laptop
        connect to <b>this</b> one.</p>
      <div class="field">
        <label>Your network name (SSID)</label>
        <input type="text" id="qsApSsid" maxlength="32">
      </div>
      <div class="field">
        <label>Your password</label>
        <input type="text" id="qsApPass" maxlength="64">
        <p class="exp">Minimum 8 characters. This is what you will type to join.</p>
      </div>
      <button class="btn alt" onclick="qsNext(1)">Back</button>
      <button class="btn" onclick="qsNext(3)">Next</button>
    </div>

    <div class="body" id="qs3" style="display:none">
      <dl class="kv"><dt>Sharing this network</dt><dd id="rv1">-</dd></dl>
      <dl class="kv"><dt>Your network name</dt><dd id="rv2">-</dd></dl>
      <dl class="kv"><dt>Your password</dt><dd id="rv3">-</dd></dl>
      <div class="note">When you press Apply the module reconnects both radios. <b>You will be
        disconnected</b> &mdash; rejoin using the name and password above, then reopen
        <code>http://192.168.4.1</code>. Give it about 20 seconds.</div>
      <button class="btn alt" onclick="qsNext(2)">Back</button>
      <button class="btn" onclick="qsApply()">Apply and reconnect</button>
    </div>
  </div>
</section>

<!-- ===================== STATUS ===================== -->
<section class="page on" id="p-status">
  <div class="cols">
    <div class="card">
      <h3><svg class="i"><use href="#ic-globe"/></svg>Internet (uplink)<span class="meta" id="m-up"></span></h3>
      <div class="body" id="c-int"></div>
    </div>
    <div class="card">
      <h3><svg class="i"><use href="#ic-wifi"/></svg>Wireless (your network)<span class="meta">2.4 GHz</span></h3>
      <div class="body" id="c-wl"></div>
    </div>
    <div class="card">
      <h3><svg class="i"><use href="#ic-route"/></svg>Routing<span class="meta" id="m-nat"></span></h3>
      <div class="body" id="c-nat"></div>
    </div>
    <div class="card">
      <h3><svg class="i"><use href="#ic-chip"/></svg>Device health</h3>
      <div class="body" id="c-dev"></div>
    </div>
  </div>
  <div class="card">
    <h3><svg class="i"><use href="#ic-cog"/></svg>Hardware &amp; firmware</h3>
    <div class="body"><div class="cols" id="c-hw"></div></div>
  </div>
</section>

<!-- ===================== INTERNET / UPLINK ===================== -->
<section class="page" id="p-internet">
  <div class="card">
    <h3><svg class="i"><use href="#ic-globe"/></svg>Upstream network</h3>
    <div class="body">
      <div class="note">This is the network the module <b>joins</b>, like the WAN port on a
        normal router. It is not the network you connect your phone to &mdash; that one is
        under <b>Wireless</b>.</div>
      <div class="check">
        <input type="checkbox" id="staEnabled">
        <div><label for="staEnabled">Enable uplink</label>
          <p class="exp">Off means the module is a standalone island: devices can join it and
            reach the settings page, but there is no internet.</p></div>
      </div>
      <div class="two">
        <div class="field"><label>Network name (SSID)</label>
          <input type="text" id="staSsid" maxlength="32">
          <p class="exp">Exact name of the existing Wi-Fi to join. Case sensitive.</p></div>
        <div class="field"><label>Password</label>
          <input type="text" id="staPass" maxlength="64">
          <p class="exp">Leave empty for an open network with no password.</p></div>
      </div>
      <div class="note"><b>The radio has one channel.</b> Once the uplink connects, your own
        network is forced onto the upstream channel, so anything connected to you drops for a
        moment and rejoins. This is normal and not a fault.</div>
    </div>
    <div class="bar"><button class="btn" onclick="save('sta',['staEnabled','staSsid','staPass','staDhcp','staIp','staGw','staMask','staDns'])">Save</button></div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-wifi"/></svg>Nearby networks</h3>
    <div class="body">
      <button class="btn alt sm" onclick="scan()">Scan</button>
      <table style="margin-top:13px"><thead><tr><th>Network name</th><th>Signal</th><th>Ch</th><th>Security</th></tr></thead>
      <tbody id="scanres"><tr><td colspan="4" style="color:var(--dim)">Not scanned yet.</td></tr></tbody></table>
      <p class="exp" style="color:var(--dim);font-size:12.2px">Tap any row to copy its name into
        the field above. Only 2.4 GHz networks appear &mdash; this chip cannot see or join 5 GHz.</p>
    </div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-net"/></svg>Uplink IP address</h3>
    <div class="body">
      <div class="check">
        <input type="checkbox" id="staDhcp">
        <div><label for="staDhcp">Get an address automatically (DHCP)</label>
          <p class="exp">Leave this on unless the upstream network requires a fixed address.
            With it on, the four fields below are ignored.</p></div>
      </div>
      <div class="two">
        <div class="field"><label>Static IP</label><input type="text" id="staIp">
          <p class="exp">Address the module claims on the upstream network.</p></div>
        <div class="field"><label>Gateway</label><input type="text" id="staGw">
          <p class="exp">The upstream router's address.</p></div>
        <div class="field"><label>Subnet mask</label><input type="text" id="staMask">
          <p class="exp">Almost always <code>255.255.255.0</code>.</p></div>
        <div class="field"><label>DNS server</label><input type="text" id="staDns">
          <p class="exp">Turns names into addresses. <code>1.1.1.1</code> works if unsure.</p></div>
      </div>
    </div>
    <div class="bar"><button class="btn" onclick="save('sta',['staEnabled','staSsid','staPass','staDhcp','staIp','staGw','staMask','staDns'])">Save</button></div>
  </div>
</section>

<!-- ===================== WIRELESS / AP ===================== -->
<section class="page" id="p-wireless">
  <div class="card">
    <h3><svg class="i"><use href="#ic-wifi"/></svg>Your network</h3>
    <div class="body">
      <div class="note">These settings control the network <b>this module broadcasts</b>.
        Changing anything here disconnects every device including this browser &mdash; that is
        expected, just rejoin with the new details.</div>
      <div class="two">
        <div class="field"><label>Network name (SSID)</label>
          <input type="text" id="apSsid" maxlength="32">
          <p class="exp">What shows up in the Wi-Fi list on your phone. 1 to 32 characters.</p></div>
        <div class="field"><label>Password</label>
          <input type="text" id="apPass" maxlength="64">
          <p class="exp">8 to 64 characters, WPA2. This is the one you type to join.</p></div>
        <div class="field"><label>Channel</label>
          <input type="number" id="apChannel" min="1" max="13">
          <p class="exp">1 to 13. Pick 1, 6 or 11 to avoid overlap. Ignored while the uplink is
            connected, because the uplink dictates the channel.</p></div>
        <div class="field"><label>Maximum devices</label>
          <input type="number" id="apMaxConn" min="1" max="8">
          <p class="exp">1 to 8. The chip's hard ceiling is 8, and it slows noticeably past 3 or 4.</p></div>
      </div>
      <div class="check">
        <input type="checkbox" id="apHidden">
        <div><label for="apHidden">Hide the network name</label>
          <p class="exp">Stops the name appearing in Wi-Fi lists. You must then type it by hand
            on every device. This is inconvenience, not security.</p></div>
      </div>
      <div class="check">
        <input type="checkbox" id="apOpen">
        <div><label for="apOpen">No password (open network)</label>
          <p class="exp">Anyone within range can join and use your uplink, and can see the
            traffic of everyone else on it. Leave this off.</p></div>
      </div>
    </div>
    <div class="bar"><button class="btn" onclick="save('ap',['apSsid','apPass','apChannel','apMaxConn','apHidden','apOpen','apIp','apGw','apMask'])">Save</button></div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-net"/></svg>Addresses handed to your devices</h3>
    <div class="body">
      <div class="two">
        <div class="field"><label>Module IP address</label><input type="text" id="apIp">
          <p class="exp">The address of this settings page. Default <code>192.168.4.1</code>.</p></div>
        <div class="field"><label>Gateway</label><input type="text" id="apGw">
          <p class="exp">Normally identical to the address above.</p></div>
        <div class="field"><label>Subnet mask</label><input type="text" id="apMask">
          <p class="exp">Leave at <code>255.255.255.0</code> unless you know why not.</p></div>
      </div>
      <div class="note">Keep this on a <b>different</b> range from the upstream network. If the
        upstream router is <code>192.168.4.x</code> too, routing breaks. Change to
        <code>192.168.5.1</code> in that case.</div>
    </div>
    <div class="bar"><button class="btn" onclick="save('ap',['apSsid','apPass','apChannel','apMaxConn','apHidden','apOpen','apIp','apGw','apMask'])">Save</button></div>
  </div>
</section>

<!-- ===================== CLIENTS ===================== -->
<section class="page" id="p-clients">
  <div class="card">
    <h3><svg class="i"><use href="#ic-users"/></svg>Connected devices</h3>
    <div class="body">
      <button class="btn alt sm" onclick="loadClients()">Refresh</button>
      <table style="margin-top:13px"><thead><tr><th>Hardware address (MAC)</th><th>IP address</th></tr></thead>
      <tbody id="clients"></tbody></table>
      <p class="exp" style="color:var(--dim);font-size:12.2px">Everything currently joined to your
        network, including this browser. The list refreshes on its own every few seconds.</p>
    </div>
  </div>
</section>

<!-- ===================== NAT ===================== -->
<section class="page" id="p-nat">
  <div class="card">
    <h3><svg class="i"><use href="#ic-route"/></svg>NAT routing</h3>
    <div class="body">
      <div class="note">NAT is what actually carries traffic between your network and the
        uplink. <b>With it off, devices join you but reach nothing.</b> Leave it on unless you
        deliberately want an isolated network.</div>
      <div class="check">
        <input type="checkbox" id="naptEnabled">
        <div><label for="naptEnabled">Enable NAT routing</label>
          <p class="exp">Rewrites addresses so your devices share the module's single upstream
            connection. Same job a home router does.</p></div>
      </div>
      <div class="two">
        <div class="field"><label>Translation table size</label>
          <input type="number" id="naptEntries" min="64" max="2048">
          <p class="exp">How many simultaneous connections can be tracked. 512 is a sane default.
            One browser tab can use a dozen. Costs about 24 bytes of memory each &mdash; set it too
            high and the module runs out of memory and reboots in a loop.</p></div>
        <div class="field"><label>Port block per device</label>
          <input type="number" id="naptPorts" min="2" max="64">
          <p class="exp">Ports reserved per connected device. 10 is fine. Only raise it if a
            device opens huge numbers of connections at once.</p></div>
      </div>
      <div class="note">Table size only changes after a <b>reboot</b>. Check free memory on the
        Status page afterwards &mdash; if it drops under about 8 KB, lower it again.</div>
    </div>
    <div class="bar"><button class="btn" onclick="save('nat',['naptEnabled','naptEntries','naptPorts'])">Save</button></div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-lock"/></svg>What this does and does not protect</h3>
    <div class="body guide">
      <p>Your password on this network encrypts the hop <b>between your device and this
        module</b>. Nothing more. Once traffic leaves the module toward the upstream network it
        travels exactly as it would have without the module &mdash; in the clear, if that network is
        open.</p>
      <p><b>What you do get:</b> a private address range, isolation from other devices on the
        upstream network, and your real hardware addresses hidden behind the module's.</p>
      <p><b>What you do not get:</b> protection from anyone monitoring the upstream network.
        For that you need a VPN, which this chip cannot run.</p>
    </div>
  </div>
</section>

<!-- ===================== SYSTEM ===================== -->
<section class="page" id="p-system">
  <div class="card">
    <h3><svg class="i"><use href="#ic-cog"/></svg>System</h3>
    <div class="body">
      <div class="two">
        <div class="field"><label>Device name</label><input type="text" id="hostname" maxlength="32">
          <p class="exp">Identifies the module on the network. With mDNS on you can reach this
            page at <code>http://thatname.local</code>.</p></div>
        <div class="field"><label>Processor speed</label>
          <select id="cpu160"><option value="0">80 MHz</option><option value="1">160 MHz</option></select>
          <p class="exp">160 MHz roughly doubles routing throughput and runs slightly warmer.
            Leave on 160 unless the module gets hot.</p></div>
        <div class="field"><label>Wi-Fi standard</label>
          <select id="phyMode"><option value="1">802.11b</option><option value="2">802.11g</option>
            <option value="3">802.11n</option></select>
          <p class="exp">n is fastest, b reaches furthest at low speed. Use n unless range is
            the problem.</p></div>
        <div class="field"><label>Power saving</label>
          <select id="sleepMode"><option value="0">None</option><option value="1">Light sleep</option>
            <option value="2">Modem sleep</option></select>
          <p class="exp">Keep this on None. The other modes save a little power but make the
            broadcast network unreliable or drop it entirely.</p></div>
      </div>
      <div class="field">
        <label>Transmit power &mdash; <span id="txLbl"></span></label>
        <input type="range" id="txPowerQ" min="0" max="82">
        <p class="exp">Maximum is 20.5 dBm and is almost always what you want. Lowering it
          shrinks range, which is only useful to deliberately limit coverage.</p>
      </div>
      <div class="check">
        <input type="checkbox" id="mdnsEnabled">
        <div><label for="mdnsEnabled">Enable mDNS name</label>
          <p class="exp">Lets you reach this page by name instead of memorising the IP address.
            Works on Apple devices and most modern Windows and Android.</p></div>
      </div>
      <div class="check">
        <input type="checkbox" id="portalEnabled">
        <div><label for="portalEnabled">Captive portal</label>
          <p class="exp">Pops this settings page up automatically when a device joins, the way
            hotel Wi-Fi does. <b>It breaks internet access for connected devices</b>, because it
            answers every name lookup with its own address. Only use it when the uplink is off.</p></div>
      </div>
    </div>
    <div class="bar"><button class="btn" onclick="save('sys',['hostname','cpu160','phyMode','txPowerQ','sleepMode','mdnsEnabled','portalEnabled'])">Save</button></div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-power"/></svg>Reboot and reset</h3>
    <div class="body">
      <p class="exp" style="margin-top:0;font-size:13.2px;color:var(--ink2)">
        <b>Reboot</b> restarts the module and keeps all your settings. Takes about 10 seconds.<br>
        <b>Factory reset</b> erases everything and returns to network
        <code>ESP-Secure</code> with password <code>changeme123</code> at
        <code>192.168.4.1</code>. Use this if you are locked out or something is badly wrong.</p>
    </div>
    <div class="bar">
      <button class="btn alt" onclick="act('reboot','Reboot now? Settings are kept.')">Reboot</button>
      <button class="btn" onclick="act('factory','Erase ALL settings and go back to defaults? The network name and password both change back.')">Factory reset</button>
    </div>
  </div>
</section>

<!-- ===================== SECURITY ===================== -->
<section class="page" id="p-security">
  <div class="card">
    <h3><svg class="i"><use href="#ic-lock"/></svg>Settings page login</h3>
    <div class="body">
      <div class="note">This locks <b>this settings page</b> only. It is separate from your
        Wi-Fi password. Without it, anyone already on your network can change these settings.</div>
      <div class="check">
        <input type="checkbox" id="authEnabled">
        <div><label for="authEnabled">Ask for a username and password</label>
          <p class="exp">Your browser will prompt on the next page load.</p></div>
      </div>
      <div class="two">
        <div class="field"><label>Username</label><input type="text" id="adminUser" maxlength="32"></div>
        <div class="field"><label>Password</label><input type="password" id="adminPass" maxlength="32">
          <p class="exp">4 to 32 characters.</p></div>
      </div>
      <div class="note"><b>Write these down.</b> If you forget them the only way back in is a
        factory reset, which needs physical access to the module.</div>
      <p class="exp" style="color:var(--dim);font-size:12.2px">Technical note: this uses HTTP basic
        authentication, sent unencrypted over your local network. It stops casual meddling by
        someone already connected. It is not strong protection.</p>
    </div>
    <div class="bar"><button class="btn" onclick="save('sec',['authEnabled','adminUser','adminPass'])">Save</button></div>
  </div>
</section>

<!-- ===================== FIRMWARE ===================== -->
<section class="page" id="p-firmware">
  <div class="card">
    <h3><svg class="i"><use href="#ic-chip"/></svg>Firmware update</h3>
    <div class="body">
      <p class="exp" style="margin-top:0;font-size:13.2px;color:var(--ink2)">
        Upload a compiled <code>.bin</code> to update the module over Wi-Fi instead of plugging
        in a USB cable.</p>
      <div class="field"><label>Firmware file</label><input type="file" id="fwfile" accept=".bin"></div>
      <progress id="fwbar" value="0" max="100" style="display:none"></progress>
      <div class="note"><b>Do not interrupt this.</b> If the upload is cut off partway the module
        may not start, and recovering it needs a USB cable and a computer. Stay close to the
        module while it uploads.</div>
    </div>
    <div class="bar"><button class="btn" onclick="upload()">Upload and restart</button></div>
  </div>
</section>

<!-- ===================== GUIDE ===================== -->
<section class="page" id="p-guide">
  <div class="card">
    <h3><svg class="i"><use href="#ic-book"/></svg>What this thing actually is</h3>
    <div class="body guide">
      <p>This module joins one Wi-Fi network and rebroadcasts it as a second, separate network
        of your own. Your devices connect to yours; the module passes their traffic along to the
        original network.</p>
      <p>It has <b>two sides</b>, and nearly all confusion comes from mixing them up:</p>
      <ul>
        <li><b>Internet (uplink)</b> &mdash; the existing network the module <em>joins</em>. Like the
          cable going into a normal router.</li>
        <li><b>Wireless</b> &mdash; the new network the module <em>creates</em>. This is the one you
          connect your phone and laptop to.</li>
      </ul>
      <p>Between them sits <b>NAT routing</b>, which does the actual forwarding. All three have
        to be working for your devices to reach the internet.</p>
    </div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-magic"/></svg>Setting it up</h3>
    <div class="body guide">
      <ol class="steps">
        <li>Open <b>Internet</b>, tick <b>Enable uplink</b>, press <b>Scan</b>, and tap the
          network you want to share. Type its password, or leave it empty if it has none. Save.</li>
        <li>The module reconnects and your device drops for a few seconds. Rejoin the module's
          network and reopen this page.</li>
        <li>Check <b>Status</b>. The Internet card should say Connected and show an IP address.
          Routing should say Active.</li>
        <li>Open <b>Wireless</b> and change the network name and password to something you
          choose. Save, then rejoin using the new details.</li>
        <li>Optionally open <b>Security</b> and put a login on this settings page.</li>
      </ol>
      <p>Prefer to be walked through it? Use the <b>Quick Setup</b> tab at the top, which does
        steps 1 and 4 together.</p>
    </div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-book"/></svg>What each page does</h3>
    <div class="body">
      <table>
        <tbody>
        <tr><td style="width:150px"><b>Status</b></td><td>Read-only. Is the uplink up, who is
          connected, how much memory is left, signal strength.</td></tr>
        <tr><td><b>Internet</b></td><td>Which existing network to join, and its password. The
          module's source of internet.</td></tr>
        <tr><td><b>Wireless</b></td><td>The name, password and address range of the network this
          module broadcasts. What your devices join.</td></tr>
        <tr><td><b>Clients</b></td><td>Devices currently connected to you, with their addresses.</td></tr>
        <tr><td><b>NAT Routing</b></td><td>The forwarding engine. Turn it off and connected
          devices reach nothing.</td></tr>
        <tr><td><b>System</b></td><td>Device name, processor speed, radio power, reboot and
          factory reset.</td></tr>
        <tr><td><b>Security</b></td><td>Puts a username and password on this settings page.</td></tr>
        <tr><td><b>Firmware</b></td><td>Update the module over Wi-Fi with a new <code>.bin</code>.</td></tr>
        </tbody>
      </table>
    </div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-cog"/></svg>When something looks wrong</h3>
    <div class="body guide">
      <h4>Devices connect but have no internet</h4>
      <p>Check three things in order: <b>Status</b> says the uplink is Connected; <b>NAT
        Routing</b> is enabled; <b>Captive portal</b> under System is switched off. Captive
        portal deliberately breaks name lookups and is the usual culprit.</p>

      <h4>Everything dropped right after I saved</h4>
      <p>Expected. Changing wireless or uplink settings restarts the radio. Wait about 20
        seconds and rejoin. If the name or password changed, use the new ones.</p>

      <h4>I cannot see my 5 GHz network in the scan</h4>
      <p>This chip is 2.4 GHz only and physically cannot see or join 5 GHz networks. Many
        routers broadcast both under similar names &mdash; join the 2.4 GHz one.</p>

      <h4>It keeps restarting by itself</h4>
      <p>Almost always memory. Lower the NAT translation table under <b>NAT Routing</b> to 256
        and reboot. Also check free memory on Status: under about 8 KB is trouble. A weak USB
        power supply causes the same symptom.</p>

      <h4>It is slow</h4>
      <p>Partly unavoidable. One radio serves both networks and shares its airtime between them,
        so expect roughly 1 to 3 Mbps at best. Fewer connected devices, 160 MHz processor speed,
        and moving the module closer to the upstream router all help.</p>

      <h4>I am locked out of this page</h4>
      <p>Factory reset. With the module plugged into a computer over USB, reflash it, or use the
        reset button on the board if it has one. Afterwards it returns to network
        <code>ESP-Secure</code> with password <code>changeme123</code>.</p>

      <h4>The page will not load at all</h4>
      <p>Confirm you are joined to the module's own network, then try <code>http://192.168.4.1</code>
        with the <code>http://</code> typed out. Phones sometimes silently switch to mobile data
        when a network has no internet &mdash; turn mobile data off while configuring.</p>
    </div>
  </div>

  <div class="card">
    <h3><svg class="i"><use href="#ic-lock"/></svg>Please read this part</h3>
    <div class="body guide">
      <p>Putting a password on your network here protects the hop <b>between your device and
        this module only</b>. Traffic leaving the module toward the upstream network is exactly
        as exposed as it would be if you connected to that network directly.</p>
      <p>So if you are using this to make a public or open network safe: <b>it does not do
        that.</b> It gives you a private address range, keeps other devices on the upstream
        network from reaching yours directly, and hides your real hardware addresses. Those are
        real benefits. Encryption of your actual traffic is not among them &mdash; that needs a VPN,
        which this chip is not powerful enough to run.</p>
      <p>Also worth knowing: sharing one network connection to several devices this way is
        against the terms of service of a lot of public and campus networks.</p>
    </div>
  </div>
</section>

</main>
</div>
<div id="toast"></div>

<script>
var $ = function(id){ return document.getElementById(id); };
var cfg = {};

var MENU = {
  quick:    [['quick','Quick Setup','ic-magic'],['guide','User Guide','ic-book']],
  basic:    [['status','Status','ic-status'],['internet','Internet','ic-globe'],
             ['wireless','Wireless','ic-wifi'],['clients','Clients','ic-users'],
             ['guide','User Guide','ic-book']],
  advanced: [['status','Status','ic-status'],['internet','Internet','ic-globe'],
             ['wireless','Wireless','ic-wifi'],['clients','Clients','ic-users'],
             ['nat','NAT Routing','ic-route'],['system','System','ic-cog'],
             ['security','Security','ic-lock'],['firmware','Firmware','ic-chip'],
             ['guide','User Guide','ic-book']]
};
var group = 'advanced', page = 'status';

function buildMenu(){
  $('side').innerHTML = MENU[group].map(function(m){
    return '<a data-p="' + m[0] + '"' + (m[0] === page ? ' class="on"' : '') + '>' +
           '<svg class="i"><use href="#' + m[2] + '"/></svg>' + m[1] + '</a>';
  }).join('');
  document.querySelectorAll('#side a').forEach(function(a){
    a.onclick = function(){ show(a.dataset.p); };
  });
}

function show(p){
  page = p;
  document.querySelectorAll('.page').forEach(function(x){ x.classList.remove('on'); });
  $('p-' + p).classList.add('on');
  buildMenu();
  $('side').classList.remove('open');
  window.scrollTo(0, 0);
}

document.querySelectorAll('.tabs button').forEach(function(b){
  b.onclick = function(){
    document.querySelectorAll('.tabs button').forEach(function(x){ x.classList.remove('on'); });
    b.classList.add('on');
    group = b.dataset.g;
    var first = MENU[group][0][0];
    var still = MENU[group].some(function(m){ return m[0] === page; });
    show(still ? page : first);
  };
});

function toast(msg){
  var t = $('toast');
  t.textContent = msg;
  t.className = 'on';
  clearTimeout(t._t);
  t._t = setTimeout(function(){ t.className = ''; }, 5000);
}
function esc(s){
  return String(s).replace(/[&<>"]/g, function(c){
    return {'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c];
  });
}
function kv(k, v){ return '<dl class="kv"><dt>' + k + '</dt><dd>' + v + '</dd></dl>'; }
function pill(on, txt){ return '<span class="pill' + (on ? '' : ' off') + '"><i></i>' + txt + '</span>'; }
function human(s){
  var d = Math.floor(s/86400), h = Math.floor(s%86400/3600), m = Math.floor(s%3600/60);
  if(d) return d + ' d ' + h + ' h';
  if(h) return h + ' h ' + m + ' m';
  if(m) return m + ' m ' + (s%60) + ' s';
  return s + ' s';
}
function bars(r){
  if(!r) return 'no signal';
  var q = r >= -55 ? 'excellent' : r >= -67 ? 'good' : r >= -75 ? 'weak' : 'very weak';
  return r + ' dBm (' + q + ')';
}

/* ---------------- status ---------------- */
function refresh(){
  fetch('/api/status').then(function(r){ return r.json(); }).then(function(s){
    var up = s.staUp;
    $('m-up').innerHTML  = pill(up, up ? 'Connected' : 'Not connected');
    $('m-nat').innerHTML = pill(s.naptReady, s.naptReady ? 'Active' : 'Inactive');

    $('c-int').innerHTML =
      kv('Network joined', up ? esc(s.staSsid) : '<span style="color:var(--dim)">none</span>') +
      kv('IP address', up ? s.staIp : '-') +
      kv('Gateway', up ? s.staGw : '-') +
      kv('DNS server', up ? s.staDns : '-') +
      kv('Signal', up ? bars(s.rssi) : '-') +
      kv('MAC address', s.staMac);

    $('c-wl').innerHTML =
      kv('Network name', esc(s.apSsid)) +
      kv('Settings page', 'http://' + s.apIp) +
      kv('Channel', s.channel) +
      kv('Devices connected', s.clients) +
      kv('MAC address', s.apMac);

    $('c-nat').innerHTML =
      kv('Forwarding', esc(s.napt)) +
      kv('Path', up ? esc(s.apSsid) + ' &rarr; ' + esc(s.staSsid)
                    : '<span style="color:var(--dim)">no uplink</span>') +
      kv('Working', (s.naptReady && up) ? 'Yes, devices have internet'
                                        : 'No, devices are isolated');

    var low = s.heap < 8000;
    $('c-dev').innerHTML =
      kv('Free memory', s.heap.toLocaleString() + ' bytes' +
         (low ? ' &mdash; <b>low, lower the NAT table</b>' : '')) +
      kv('Memory fragmentation', s.frag + ' %') +
      kv('Processor', s.cpu + ' MHz') +
      kv('Running for', human(s.uptime)) +
      kv('Last restart', esc(s.reset));

    $('c-hw').innerHTML =
      '<div>' + kv('Chip ID', s.chipid) + kv('Flash size', (s.flash/1048576).toFixed(0) + ' MB') +
        kv('Firmware size', Math.round(s.sketch/1024) + ' KB') + '</div>' +
      '<div>' + kv('Space for updates', Math.round(s.freesketch/1024) + ' KB') +
        kv('Core version', esc(s.core)) + kv('SDK version', esc(s.sdk)) + '</div>';
  }).catch(function(){});
}

function loadClients(){
  fetch('/api/clients').then(function(r){ return r.json(); }).then(function(d){
    $('clients').innerHTML = d.clients.length
      ? d.clients.map(function(c){ return '<tr><td>' + c.mac + '</td><td>' + c.ip + '</td></tr>'; }).join('')
      : '<tr><td colspan="2" style="color:var(--dim)">Nothing connected right now.</td></tr>';
  }).catch(function(){});
}

/* ---------------- scan ---------------- */
function scan(){
  var busy = '<tr><td colspan="4" style="color:var(--dim)">Scanning, about 3 seconds...</td></tr>';
  $('scanres').innerHTML = busy;
  $('qsscan').innerHTML = busy;
  fetch('/api/scan').then(function(r){ return r.json(); }).then(function(d){
    if(!d.nets.length){
      var none = '<tr><td colspan="4" style="color:var(--dim)">No 2.4 GHz networks found.</td></tr>';
      $('scanres').innerHTML = none; $('qsscan').innerHTML = none;
      return;
    }
    d.nets.sort(function(a,b){ return b.rssi - a.rssi; });
    var rows = d.nets.map(function(n){
      return '<tr class="pickable" data-s="' + esc(n.ssid) + '"><td>' +
        (esc(n.ssid) || '<span style="color:var(--dim)">hidden network</span>') +
        '</td><td>' + bars(n.rssi) + '</td><td>' + n.ch + '</td><td>' +
        (n.open ? 'Open, no password' : 'Password required') + '</td></tr>';
    }).join('');
    $('scanres').innerHTML = rows;
    $('qsscan').innerHTML = rows;
    document.querySelectorAll('tr.pickable').forEach(function(tr){
      tr.onclick = function(){
        var s = tr.dataset.s;
        if(page === 'quick'){ $('qsSsid').value = s; }
        else { $('staSsid').value = s; $('staEnabled').checked = true; }
        toast('Selected "' + s + '" - now enter its password');
      };
    });
  }).catch(function(){ toast('Scan failed, try again'); });
}

/* ---------------- config ---------------- */
function loadCfg(){
  return fetch('/api/config').then(function(r){ return r.json(); }).then(function(c){
    cfg = c;
    for(var k in c){
      var e = $(k);
      if(!e) continue;
      if(e.type === 'checkbox') e.checked = !!c[k];
      else e.value = c[k];
    }
    $('txLbl').textContent = (c.txPowerQ/4).toFixed(2) + ' dBm';
    sync();
  });
}
function sync(){
  $('apPass').disabled = $('apOpen').checked;
  var d = $('staDhcp').checked;
  ['staIp','staGw','staMask','staDns'].forEach(function(i){ $(i).disabled = d; });
}
document.addEventListener('change', function(e){
  if(e.target.id === 'apOpen' || e.target.id === 'staDhcp') sync();
  if(e.target.id === 'txPowerQ') $('txLbl').textContent = (e.target.value/4).toFixed(2) + ' dBm';
});
document.addEventListener('input', function(e){
  if(e.target.id === 'txPowerQ') $('txLbl').textContent = (e.target.value/4).toFixed(2) + ' dBm';
});

var ROUTES = { ap:'/api/ap', sta:'/api/sta', nat:'/api/nat', sys:'/api/system', sec:'/api/auth' };

function post(url, body){
  return fetch(url, { method:'POST',
    headers:{'Content-Type':'application/x-www-form-urlencoded'}, body:body })
    .then(function(r){ return r.json(); });
}

function save(which, fields){
  var b = new URLSearchParams();
  fields.forEach(function(f){
    var e = $(f);
    if(!e) return;
    b.append(f, e.type === 'checkbox' ? (e.checked ? '1' : '0') : e.value);
  });
  post(ROUTES[which], b.toString()).then(function(d){
    toast(d.msg);
    if(d.ok && d.reboot && confirm('Reboot now to apply this?')) {
      fetch('/api/reboot', {method:'POST'}).catch(function(){});
    }
    if(d.ok) setTimeout(loadCfg, 2500);
  }).catch(function(){
    toast('No reply - the radio is probably restarting. Rejoin and reload the page.');
  });
}

function act(which, msg){
  if(!confirm(msg)) return;
  fetch('/api/' + which, {method:'POST'})
    .then(function(r){ return r.json(); })
    .then(function(d){ toast(d.msg); })
    .catch(function(){ toast('Module is restarting'); });
}

/* ---------------- quick setup ---------------- */
function qsNext(n){
  [1,2,3].forEach(function(i){
    $('qs' + i).style.display = (i === n) ? 'block' : 'none';
    $('ws' + i).className = (i === n) ? 'on' : '';
  });
  if(n === 2 && !$('qsApSsid').value){
    $('qsApSsid').value = cfg.apSsid || 'ESP-Secure';
    $('qsApPass').value = cfg.apPass || '';
  }
  if(n === 3){
    $('rv1').textContent = $('qsSsid').value || '(none - no internet)';
    $('rv2').textContent = $('qsApSsid').value;
    $('rv3').textContent = $('qsApPass').value;
  }
}

function qsApply(){
  var apS = $('qsApSsid').value, apP = $('qsApPass').value;
  if(apS.length < 1){ toast('Give your network a name'); return; }
  if(apP.length < 8){ toast('Your password needs at least 8 characters'); return; }

  var staB = new URLSearchParams();
  staB.append('staEnabled', $('qsSsid').value ? '1' : '0');
  staB.append('staSsid', $('qsSsid').value);
  staB.append('staPass', $('qsPass').value);
  staB.append('staDhcp', '1');
  ['staIp','staGw','staMask','staDns'].forEach(function(f){ staB.append(f, cfg[f] || ''); });

  post('/api/sta', staB.toString()).then(function(d){
    if(!d.ok){ toast(d.msg); return; }
    var apB = new URLSearchParams();
    apB.append('apSsid', apS);
    apB.append('apPass', apP);
    apB.append('apOpen', '0');
    apB.append('apChannel', cfg.apChannel || 1);
    apB.append('apMaxConn', cfg.apMaxConn || 4);
    apB.append('apHidden', '0');
    ['apIp','apGw','apMask'].forEach(function(f){ apB.append(f, cfg[f] || ''); });
    setTimeout(function(){
      post('/api/ap', apB.toString()).then(function(d2){
        toast(d2.msg);
      }).catch(function(){
        toast('Applied. Rejoin "' + apS + '" with your new password, then open http://192.168.4.1');
      });
    }, 1500);
  }).catch(function(){
    toast('Applied. Rejoin "' + apS + '" with your new password, then open http://192.168.4.1');
  });
}

/* ---------------- OTA ---------------- */
function upload(){
  var f = $('fwfile').files[0];
  if(!f){ toast('Choose a .bin file first'); return; }
  if(!confirm('Flash ' + f.name + ' (' + Math.round(f.size/1024) + ' KB)? Do not interrupt it.')) return;
  var fd = new FormData();
  fd.append('firmware', f, f.name);
  var x = new XMLHttpRequest(), bar = $('fwbar');
  bar.style.display = 'block';
  x.upload.onprogress = function(e){ if(e.lengthComputable) bar.value = e.loaded/e.total*100; };
  x.onload = function(){
    try { toast(JSON.parse(x.responseText).msg); }
    catch(err){ toast('Upload finished, module is restarting'); }
  };
  x.onerror = function(){ toast('Upload failed'); };
  x.open('POST', '/update');
  x.send(fd);
}

buildMenu();
loadCfg();
refresh();
loadClients();
setInterval(refresh, 5000);
setInterval(loadClients, 8000);
</script>
</body>
</html>
)HTMLPAGE";
