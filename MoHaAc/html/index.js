const Toast = Swal.mixin({
    toast: true, position: 'top-end', showConfirmButton: false, timer: 3000, timerProgressBar: true,
    didOpen: (t) => { t.addEventListener('mouseenter', Swal.stopTimer); t.addEventListener('mouseleave', Swal.resumeTimer); }
});

let players = [], bans = [], logs = [];
let espSettings = {};
let wsConnected = false;
let mediaRecorder = null;
let recordedChunks = [];
let ocrEngine = null;
let sessionToken = null;
let selectedPlayerId = null;

const resourceName = 'moha';
const pages = ['dashboard', 'players-content', 'vehicles-content', 'model-content', 'tools-content', 'esp-content', 'announce-content', 'bans-content', 'logs-content', 'ocr-content', 'detect3d-content'];

function switchPage(pageId) {
    pages.forEach(p => $('#' + p).removeClass('active').hide());
    $('#' + pageId).addClass('active').show();
    $('.nav-item').removeClass('active');
    $(`.nav-item[data-page="${pageId}"]`).addClass('active');
    if (pageId === 'dashboard') renderDashboard();
    else if (pageId === 'players-content') renderPlayers();
    else if (pageId === 'vehicles-content') renderVehicles();
    else if (pageId === 'model-content') renderModels();
    else if (pageId === 'bans-content') renderBans();
    else if (pageId === 'logs-content') renderLogs();
}

function sendNUI(event, data) {
    data = data || {};
    if (sessionToken) data._token = sessionToken;
    $.post('https://' + resourceName + '/' + event, JSON.stringify(data));
}

function fetchPlayers() { sendNUI('getPlayers', {}); }
function fetchBans() { sendNUI('getBanList', {}); }
function fetchLogs() { sendNUI('getLogs', {}); }

function renderDashboard() {
    let online = players.length;
    let admins = players.filter(p => p.isAdmin).length;
    let recent = logs.slice(0, 50);
    let html = '';
    recent.forEach(l => {
        let type = (l.type || l.event || 'log').toLowerCase();
        let badge = type === 'ban' ? 'tag-danger' : type === 'kick' ? 'tag-warning' : 'tag-info';
        html += `<tr><td>${l.time || ''}</td><td>${l.player || l.name || 'Unknown'}</td><td>${l.type || l.event || 'log'}</td><td><span class="tag ${badge}">${type}</span></td></tr>`;
    });
    $('#dash-players').text(online);
    $('#dash-admins').text(admins);
    $('#dash-bans').text(bans.length);
    $('#dash-detections').text(logs.length);
    $('#dash-detections-table tbody').html(html || '<tr><td colspan="4" style="text-align:center;padding:20px;color:var(--text-muted);">No detections recorded</td></tr>');
}

function renderPlayers() {
    let search = ($('#player-search').val() || '').toLowerCase();
    let filtered = players.filter(p => (p.name || '').toLowerCase().includes(search) || String(p.id).includes(search));
    let html = '';
    filtered.forEach(p => {
        let trust = p.trustScore !== undefined ? p.trustScore : 'N/A';
        let trustClass = trust >= 80 ? 'tag-success' : trust >= 50 ? 'tag-warning' : 'tag-danger';
        let selected = selectedPlayerId === p.id ? 'style="background:var(--bg-hover);border-left:3px solid var(--accent-1);"' : '';
        html += `<tr ${selected} onclick="selectPlayer(${p.id})" style="cursor:pointer;">
            <td style="font-weight:600;color:var(--text-primary);">${p.id}</td>
            <td>${p.name || 'Unknown'}</td>
            <td><span class="tag ${trustClass}">${trust}</span></td>
            <td>${p.ping || 0}ms</td>
            <td>
                <button class="btn btn-danger btn-xs" onclick="event.stopPropagation();banPlayer(${p.id})"><i class="fa-solid fa-gavel"></i></button>
                <button class="btn btn-warning btn-xs" onclick="event.stopPropagation();kickPlayer(${p.id})"><i class="fa-solid fa-right-from-bracket"></i></button>
                <button class="btn btn-primary btn-xs" onclick="event.stopPropagation();spectatePlayer(${p.id})"><i class="fa-solid fa-eye"></i></button>
                <button class="btn btn-success btn-xs" onclick="event.stopPropagation();bringPlayer(${p.id})"><i class="fa-solid fa-hand"></i></button>
                <button class="btn btn-ghost btn-xs" onclick="event.stopPropagation();screenshotPlayer(${p.id})"><i class="fa-solid fa-camera"></i></button>
                <button class="btn btn-ghost btn-xs" onclick="event.stopPropagation();freezePlayer(${p.id})"><i class="fa-solid fa-snowflake"></i></button>
            </td>
        </tr>`;
    });
    $('#players-table tbody').html(html || '<tr><td colspan="5" style="text-align:center;padding:20px;color:var(--text-muted);">No players online</td></tr>');
}

function selectPlayer(id) {
    selectedPlayerId = selectedPlayerId === id ? null : id;
    renderPlayers();
    if (selectedPlayerId !== null) {
        Toast.fire({ icon: 'info', title: 'Player ' + selectedPlayerId + ' selected', timer: 1500 });
    }
}

function renderVehicles() {
    let search = ($('#veh-search').val() || '').toLowerCase();
    let cat = $('#veh-category').val();
    let vehData = window.vehiclesData || getDefaultVehicles();
    let filtered = vehData.filter(v => {
        if (cat !== 'all' && v.category !== cat) return false;
        return v.name.toLowerCase().includes(search) || v.model.toLowerCase().includes(search);
    });
    let html = '';
    filtered.forEach(v => {
        let img = v.image || `https://docs.fivem.net/vehicles/${v.model}.webp`;
        html += `<div class="item-card" onclick="spawnVehicle('${v.model}')">
            <img src="${img}" onerror="this.style.display='none';this.nextElementSibling.style.display='flex';" onload="this.style.display='block';this.nextElementSibling.style.display='none';">
            <div class="item-placeholder" style="display:none;"><i class="fa-solid fa-car"></i></div>
            <div class="item-info"><div class="item-name">${v.name}</div><div class="item-model">${v.model}</div></div>
        </div>`;
    });
    $('#veh-list').html(html || '<p style="grid-column:1/-1;text-align:center;padding:40px;color:var(--text-muted);font-size:13px;">No vehicles found</p>');
}

function renderModels() {
    let search = ($('#model-search').val() || '').toLowerCase();
    let cat = $('#model-category').val();
    let modelData = window.pedModelsData || getDefaultModels();
    let filtered = modelData.filter(m => {
        if (cat !== 'all' && m.category !== cat) return false;
        return m.name.toLowerCase().includes(search) || m.model.toLowerCase().includes(search);
    });
    let html = '';
    filtered.forEach(m => {
        html += `<div class="item-card" onclick="setModel('${m.model}')">
            <div class="item-placeholder"><i class="fa-solid fa-user"></i></div>
            <div class="item-info"><div class="item-name">${m.name}</div><div class="item-model">${m.model}</div></div>
        </div>`;
    });
    $('#model-list').html(html || '<p style="grid-column:1/-1;text-align:center;padding:40px;color:var(--text-muted);font-size:13px;">No models found</p>');
}

function renderBans() {
    let search = ($('#ban-search').val() || '').toLowerCase();
    let filtered = bans.filter(b => (b.playerName || '').toLowerCase().includes(search) || (b.banID || '').includes(search));
    let html = '';
    filtered.forEach(b => {
        html += `<tr>
            <td style="font-family:monospace;font-size:11px;font-weight:600;color:var(--text-primary);">${b.banID || 'N/A'}</td>
            <td>${b.playerName || 'Unknown'}</td>
            <td>${b.reason || 'No reason'}</td>
            <td style="font-size:11px;">${b.date || b.bannedAt || ''}</td>
            <td><button class="btn btn-success btn-xs" onclick="unbanPlayer('${b.banID}')"><i class="fa-solid fa-check"></i> Unban</button></td>
        </tr>`;
    });
    $('#bans-table tbody').html(html || '<tr><td colspan="5" style="text-align:center;padding:20px;color:var(--text-muted);">No bans found</td></tr>');
}

function renderLogs() {
    let search = ($('#logs-search').val() || '').toLowerCase();
    let filtered = logs.filter(l => JSON.stringify(l).toLowerCase().includes(search));
    let html = '';
    filtered.slice(0, 200).forEach(l => {
        let type = (l.type || l.event || 'log').toLowerCase();
        let badge = type === 'ban' ? 'tag-danger' : type === 'kick' ? 'tag-warning' : 'tag-info';
        html += `<tr>
            <td style="font-size:11px;">${l.time || ''}</td>
            <td><span class="tag ${badge}">${type}</span></td>
            <td style="font-size:11px;color:var(--text-secondary);">${l.message || l.reason || ''}</td>
        </tr>`;
    });
    $('#logs-table tbody').html(html || '<tr><td colspan="3" style="text-align:center;padding:20px;color:var(--text-muted);">No logs found</td></tr>');
}

// Player Actions
function banPlayer(id) { sendNUI('banPlayer', { playerId: id }); }
function kickPlayer(id) { sendNUI('kickPlayer', { playerId: id }); }
function freezePlayer(id) { sendNUI('freezePlayer', { playerId: id }); }
function spectatePlayer(id) { sendNUI('spectatePlayer', { playerId: id }); }
function bringPlayer(id) { sendNUI('bringPlayer', { playerId: id }); }
function gotoPlayer(id) { sendNUI('gotoPlayer', { playerId: id }); }
function screenshotPlayer(id) { sendNUI('requestPlayerScreenshot', { playerId: id }); }

// Vehicle Actions
function spawnVehicle(model) { sendNUI('spawnVehicle', { model: model }); }
function setModel(model) { sendNUI('setModel', { model: model }); }

// Ban Actions
function unbanPlayer(banID) {
    Swal.fire({ title: 'Unban Player?', text: 'Release ban ' + banID + '?', icon: 'question', showCancelButton: true, confirmButtonText: 'Unban', confirmButtonColor: '#22c55e', background: '#111827', color: '#f1f5f9' }).then(r => {
        if (r.isConfirmed) sendNUI('unbanPlayer', { banID: banID });
    });
}

// Tool Actions
$(document).on('click', '.tool-btn', function() {
    let tool = $(this).data('tool');
    let tpX = $('#tp-x').val(), tpY = $('#tp-y').val(), tpZ = $('#tp-z').val();
    let spectateId = $('#spectate-id').val() || selectedPlayerId;
    let bringId = $('#bring-id').val() || selectedPlayerId;
    let gotoId = $('#goto-id').val() || selectedPlayerId;
    switch (tool) {
        case 'freecam': sendNUI('freecam', {}); break;
        case 'noclip': sendNUI('noclip', {}); break;
        case 'invisible': sendNUI('invisible', {}); break;
        case 'godmode': sendNUI('godmode', {}); break;
        case 'heal': sendNUI('heal', {}); break;
        case 'armour': sendNUI('armour', {}); break;
        case 'giveweapons': sendNUI('giveweapons', {}); break;
        case 'removeweapons': sendNUI('removeweapons', {}); break;
        case 'suicide': sendNUI('suicide', {}); break;
        case 'deletevehicles': sendNUI('deleteAllVehicles', {}); break;
        case 'deletepeds': sendNUI('deleteAllPeds', {}); break;
        case 'deleteobjects': sendNUI('deleteAllObjects', {}); break;
        case 'deletevehicle': sendNUI('deleteVehicle', {}); break;
        case 'tpwaypoint': sendNUI('teleportToWaypoint', {}); break;
        case 'tpcoords': sendNUI('teleportToCoords', { x: parseFloat(tpX) || 0, y: parseFloat(tpY) || 0, z: parseFloat(tpZ) || 0 }); break;
        case 'spectate': sendNUI('spectatePlayer', { playerId: parseInt(spectateId) || 0 }); break;
        case 'bring': sendNUI('bringPlayer', { playerId: parseInt(bringId) || 0 }); break;
        case 'goto': sendNUI('gotoPlayer', { playerId: parseInt(gotoId) || 0 }); break;
    }
    Toast.fire({ icon: 'success', title: tool.charAt(0).toUpperCase() + tool.slice(1), timer: 1500 });
});

// ESP Toggle clicks
$(document).on('click', '.toggle', function() {
    $(this).toggleClass('active');
    let key = $(this).data('toggle').replace('esp-', '');
    espSettings[key] = $(this).hasClass('active');
});

$(document).on('input', '.color-input', function() {
    let key = this.id.replace('esp-', '').replace('-color', '') + 'Color';
    espSettings[key] = this.value;
});

$('#esp-save').click(function() {
    $('.toggle').each(function() {
        let key = $(this).data('toggle').replace('esp-', '');
        espSettings[key] = $(this).hasClass('active');
    });
    $('.color-input').each(function() {
        let key = this.id.replace('esp-', '').replace('-color', '') + 'Color';
        espSettings[key] = this.value;
    });
    sendNUI('updateESP', espSettings);
    Toast.fire({ icon: 'success', title: 'ESP configuration saved' });
});

$('#esp-reset').click(function() {
    $('.toggle').removeClass('active');
    $('#esp-names, #esp-boxes, #esp-health').addClass('active');
    $('#esp-box-color').val('#ff0000'); $('#esp-name-color').val('#ffffff');
    $('#esp-line-color').val('#00ff00'); $('#esp-health-color').val('#00ff00');
    $('#esp-enemy-color').val('#ff0000'); $('#esp-team-color').val('#00ff00');
    $('#esp-chams-color').val('#ff00ff');
    Toast.fire({ icon: 'info', title: 'ESP reset to defaults' });
});

// Announcement
$('#ann-send').click(function() {
    let msg = $('#ann-message').val();
    let header = $('#ann-header').val();
    let pos = $('#ann-position').val();
    let duration = parseInt($('#ann-duration').val()) || 5000;
    if (!msg) { Toast.fire({ icon: 'error', title: 'Please enter a message' }); return; }
    sendNUI('sendAnnouncement', { message: msg, header: header, position: pos, duration: duration });
    Toast.fire({ icon: 'success', title: 'Announcement sent to all players' });
});

// OCR
$('#ocr-capture').click(function() {
    $('#ocr-preview').html('<div class="spinner" style="width:24px;height:24px;border-width:2px;"></div><span style="margin-top:8px;">Capturing...</span>');
    sendNUI('captureScreenshot', {});
});
$(document).on('moha:screenshotResult', function(e, data) {
    if (data.url) {
        $('#ocr-preview').html(`<img src="${data.url}">`);
        analyzeOCR(data.url);
    }
});
async function analyzeOCR(url) {
    $('#ocr-result').html('<span style="color:var(--warning);">Analyzing with OCR...</span>');
    try {
        if (!ocrEngine) {
            if (typeof Tesseract === 'undefined') { $('#ocr-result').html('<span style="color:var(--danger);">Tesseract not loaded</span>'); return; }
            ocrEngine = await Tesseract.createWorker('eng');
        }
        let { data: { text } } = await ocrEngine.recognize(url);
        let keywords = ['ESP', 'WALLHACK', 'AIMBOT', 'GODMODE', 'SPEEDHACK', 'NOCLIP', 'TELEPORT', 'MENU', 'CHEAT', 'TRAINER', 'INJECT', 'DLL', 'HAX', 'HACK'];
        let found = keywords.filter(k => text.toUpperCase().includes(k));
        let result = '';
        if (found.length > 0) result += `<span style="color:var(--danger);font-weight:600;">⚠ Suspicious: ${found.join(', ')}</span>\n\n`;
        result += `<span style="color:var(--success);">OCR Complete (${text.length} chars)</span>\n\n`;
        result += text.slice(0, 500);
        $('#ocr-result').html(result);
    } catch (e) {
        $('#ocr-result').html(`<span style="color:var(--danger);">OCR Error: ${e.message}</span>`);
    }
}

// Video Recording
let mediaStream = null;
$('#vid-start').click(async function() {
    try {
        let canvas = document.getElementById('detection-canvas') || document.createElement('canvas');
        canvas.width = 1920; canvas.height = 1080;
        mediaStream = canvas.captureStream(30);
        recordedChunks = [];
        mediaRecorder = new MediaRecorder(mediaStream, { mimeType: 'video/webm' });
        mediaRecorder.ondataavailable = e => { if (e.data.size > 0) recordedChunks.push(e.data); };
        mediaRecorder.onstop = () => {
            let blob = new Blob(recordedChunks, { type: 'video/webm' });
            let url = URL.createObjectURL(blob);
            $('#vid-preview').html(`<video src="${url}" controls></video>`);
            $('#vid-status').text(`Saved: ${(blob.size / 1024 / 1024).toFixed(1)}MB`).css('color', 'var(--success)');
            sendNUI('saveVideoEvidence', { blob: url });
        };
        mediaRecorder.start(1000);
        $('#vid-start').prop('disabled', true);
        $('#vid-stop').prop('disabled', false);
        $('#vid-status').text('Recording...').css('color', 'var(--danger)');
    } catch (e) {
        $('#vid-status').text('Error: ' + e.message).css('color', 'var(--danger)');
    }
});
$('#vid-stop').click(function() {
    if (mediaRecorder && mediaRecorder.state === 'recording') {
        mediaRecorder.stop();
        $('#vid-start').prop('disabled', false);
        $('#vid-stop').prop('disabled', true);
    }
});

// NUI Message Handler
window.addEventListener('message', function(event) {
    let data = event.data;
    if (!data) return;
    switch (data.type) {
        case 'setToken':
            sessionToken = data.token;
            break;
        case 'syncPlayers':
            players = data.players || [];
            if ($('#players-content').is(':visible')) renderPlayers();
            if ($('#dashboard').is(':visible')) renderDashboard();
            break;
        case 'syncBans':
            bans = data.bans || [];
            if ($('#bans-content').is(':visible')) renderBans();
            if ($('#dashboard').is(':visible')) renderDashboard();
            break;
        case 'syncLogs':
            logs = data.logs || [];
            if ($('#logs-content').is(':visible')) renderLogs();
            if ($('#dashboard').is(':visible')) renderDashboard();
            break;
        case 'screenshotResult':
            $(document).trigger('moha:screenshotResult', [data]);
            break;
        case 'wsStatus':
            wsConnected = data.connected;
            $('#ws-status').text(wsConnected ? 'Connected' : 'Disconnected');
            $('#ws-status').toggleClass('connected', wsConnected).toggleClass('disconnected', !wsConnected);
            break;
        case 'requestPin':
            $('#pin-modal').css('display', 'flex');
            $('#pin-input').val('').focus();
            $('#pin-error').hide();
            $('#container').hide();
            break;
        case 'pinResult':
            if (data.success) {
                $('#pin-modal').hide();
                $('#container').show();
                fetchPlayers(); fetchBans(); fetchLogs();
            } else {
                $('#pin-error').text(data.message || 'Invalid PIN').show();
                $('#pin-input').val('').focus();
            }
            break;
        case 'open':
            $('#container').show();
            fetchPlayers(); fetchBans(); fetchLogs();
            break;
        case 'close':
            $('#container').hide();
            break;
    }
});

// Search & Refresh
$(document).on('input', '#player-search', renderPlayers);
$(document).on('input', '#ban-search', renderBans);
$(document).on('input', '#logs-search', renderLogs);
$(document).on('input', '#veh-search', renderVehicles);
$(document).on('input', '#model-search', renderModels);
$(document).on('change', '#veh-category', renderVehicles);
$(document).on('change', '#model-category', renderModels);
$('#refresh-players').click(fetchPlayers);
$('#refresh-bans').click(fetchBans);
$('#refresh-logs').click(fetchLogs);

// Navigation
$(document).on('click', '#exit', function() { sendNUI('close', {}); $('#container').hide(); });
$(document).on('click', '.nav-item:not(.exit)', function() {
    switchPage($(this).data('page'));
});

// WebSocket
function connectWS(port) {
    if (!port) return;
    try {
        let ws = new WebSocket('ws://127.0.0.1:' + port);
        ws.onopen = () => { wsConnected = true; $('#ws-status').toggleClass('connected disconnected').text('Connected'); };
        ws.onclose = () => { wsConnected = false; $('#ws-status').toggleClass('connected disconnected').text('Disconnected'); setTimeout(() => connectWS(port), 5000); };
        ws.onmessage = (e) => {
            try { let d = JSON.parse(e.data); handleWSMessage(d); } catch (err) {}
        };
    } catch (e) {}
}
function handleWSMessage(d) {}

// Default vehicle data
window.getDefaultVehicles = function() {
    return [
        { name: 'Adder', model: 'adder', category: 'sports' }, { name: 'Zentorno', model: 'zentorno', category: 'sports' },
        { name: 'T20', model: 't20', category: 'sports' }, { name: 'Osiris', model: 'osiris', category: 'sports' },
        { name: 'RE-7B', model: 're7b', category: 'sports' }, { name: 'Nero', model: 'nero', category: 'sports' },
        { name: 'Vagner', model: 'vagner', category: 'sports' }, { name: 'X80 Proto', model: 'x80', category: 'sports' },
        { name: 'Autarch', model: 'autarch', category: 'sports' }, { name: 'Cyclone', model: 'cyclone', category: 'sports' },
        { name: 'Visione', model: 'visione', category: 'sports' }, { name: 'Tezeract', model: 'tezeract', category: 'sports' },
        { name: 'Thrax', model: 'thrax', category: 'sports' }, { name: 'Pariah', model: 'pariah', category: 'sports' },
        { name: 'Gauntlet', model: 'gauntlet', category: 'muscle' }, { name: 'Dominator', model: 'dominator', category: 'muscle' },
        { name: 'Sabre GT', model: 'sabregt', category: 'muscle' }, { name: 'Dukes', model: 'dukes', category: 'muscle' },
        { name: 'Buffalo', model: 'buffalo', category: 'muscle' }, { name: 'Rapid GT', model: 'rapidgt', category: 'muscle' },
        { name: 'Baller', model: 'baller', category: 'suvs' }, { name: 'Cavalcade', model: 'cavalcade', category: 'suvs' },
        { name: 'Dubsta', model: 'dubsta', category: 'suvs' }, { name: 'Gresley', model: 'gresley', category: 'suvs' },
        { name: 'Patriot', model: 'patriot', category: 'suvs' }, { name: 'Radi', model: 'radi', category: 'suvs' },
        { name: 'Sultan', model: 'sultan', category: 'sedans' }, { name: 'Schafter', model: 'schafter', category: 'sedans' },
        { name: 'Tailgater', model: 'tailgater', category: 'sedans' }, { name: 'Super Diamond', model: 'superd', category: 'sedans' },
        { name: 'Oracle', model: 'oracle', category: 'sedans' }, { name: 'Akuma', model: 'akuma', category: 'motorcycles' },
        { name: 'Bati 801', model: 'bati', category: 'motorcycles' }, { name: 'Sanc BF', model: 'sanctus', category: 'motorcycles' },
        { name: 'Oppressor', model: 'oppressor', category: 'motorcycles' }, { name: 'Oppressor MK2', model: 'oppressor2', category: 'motorcycles' },
        { name: 'Buzzard', model: 'buzzard', category: 'helicopters' }, { name: 'Maverick', model: 'maverick', category: 'helicopters' },
        { name: 'Savage', model: 'savage', category: 'helicopters' }, { name: 'Valkyrie', model: 'valkyrie', category: 'helicopters' },
        { name: 'Cargobob', model: 'cargobob', category: 'helicopters' }, { name: 'Hydra', model: 'hydra', category: 'planes' },
        { name: 'Lazer', model: 'lazer', category: 'planes' }, { name: 'Besra', model: 'besra', category: 'planes' },
        { name: 'Nimbus', model: 'nimbus', category: 'planes' }, { name: 'Miljet', model: 'miljet', category: 'planes' },
        { name: 'Dinghy', model: 'dinghy', category: 'boats' }, { name: 'Speeder', model: 'speeder', category: 'boats' },
        { name: 'Tropic', model: 'tropic', category: 'boats' }, { name: 'Squalo', model: 'squalo', category: 'boats' },
        { name: 'Packer', model: 'packer', category: 'commercial' }, { name: 'Phantom', model: 'phantom', category: 'commercial' },
        { name: 'Benson', model: 'benson', category: 'commercial' }, { name: 'Hauler', model: 'hauler', category: 'commercial' },
        { name: 'Police', model: 'police', category: 'emergency' }, { name: 'Police 2', model: 'police2', category: 'emergency' },
        { name: 'Police 3', model: 'police3', category: 'emergency' }, { name: 'Police 4', model: 'police4', category: 'emergency' },
        { name: 'FBI', model: 'fbi', category: 'emergency' }, { name: 'FBI 2', model: 'fbi2', category: 'emergency' },
        { name: 'Ambulance', model: 'ambulance', category: 'emergency' }, { name: 'Fire Truck', model: 'firetruk', category: 'emergency' },
        { name: 'Rhino', model: 'rhino', category: 'military' }, { name: 'Barracks', model: 'barracks', category: 'military' },
        { name: 'Crusader', model: 'crusader', category: 'military' }, { name: 'Insurgent', model: 'insurgent', category: 'military' },
        { name: 'Khanjali', model: 'khanjali', category: 'military' },
    ];
};

window.getDefaultModels = function() {
    return [
        { name: 'Michael', model: 'mp_m_freemode_01', category: 'story' }, { name: 'Franklin', model: 'mp_m_freemode_01', category: 'story' },
        { name: 'Trevor', model: 'mp_m_freemode_01', category: 'story' }, { name: 'Lamar', model: 'player_one', category: 'story' },
        { name: 'Male Freemode', model: 'mp_m_freemode_01', category: 'ambient' }, { name: 'Female Freemode', model: 'mp_f_freemode_01', category: 'ambient' },
        { name: 'Cop', model: 's_m_y_cop_01', category: 'law' }, { name: 'State Trooper', model: 's_m_y_state_trooper_01', category: 'law' },
        { name: 'Sheriff', model: 's_m_y_sheriff_01', category: 'law' }, { name: 'FIB', model: 's_m_y_fiboffice_02', category: 'law' },
        { name: 'SWAT', model: 's_m_y_swat_01', category: 'law' }, { name: 'Ranger', model: 's_m_y_ranger_01', category: 'law' },
        { name: 'Marine', model: 's_m_y_marine_01', category: 'military' }, { name: 'Pilot', model: 's_m_y_pilot_01', category: 'military' },
        { name: 'Soldier', model: 's_m_y_army_01', category: 'military' }, { name: 'Hooker', model: 'csb_stripper_01', category: 'ambient' },
        { name: 'Doctor', model: 's_m_m_doctor_01', category: 'hospital' }, { name: 'Nurse', model: 's_f_y_nurse_01', category: 'hospital' },
        { name: 'Paramedic', model: 's_m_y_paramedic_01', category: 'hospital' }, { name: 'Ballas', model: 'g_m_y_ballaeat_01', category: 'gang' },
        { name: 'Families', model: 'g_m_y_famfor_01', category: 'gang' }, { name: 'Vagos', model: 'g_m_y_mexgoon_01', category: 'gang' },
        { name: 'Lost MC', model: 'g_m_y_lost_01', category: 'gang' }, { name: 'Triads', model: 'g_m_y_triado_01', category: 'gang' },
        { name: 'Cat', model: 'a_c_cat_01', category: 'animal' }, { name: 'Dog', model: 'a_c_dog_01', category: 'animal' },
        { name: 'Rottweiler', model: 'a_c_rottweiler_01', category: 'animal' }, { name: 'Husky', model: 'a_c_husky_01', category: 'animal' },
        { name: 'Chicken', model: 'a_c_chicken_01', category: 'animal' }, { name: 'Cow', model: 'a_c_cow_01', category: 'animal' },
        { name: 'Pig', model: 'a_c_pig_01', category: 'animal' }, { name: 'Deer', model: 'a_c_deer_01', category: 'animal' },
        { name: 'Rabbit', model: 'a_c_rabbit_01', category: 'animal' }, { name: 'Rat', model: 'a_c_rat_01', category: 'animal' },
        { name: 'Mountain Lion', model: 'a_c_mtlion_01', category: 'animal' }, { name: 'Shark', model: 'a_c_shark_tiger_01', category: 'animal' },
    ];
};

// Admin PIN Handling
$(document).on('click', '#pin-submit', function() {
    let pin = $('#pin-input').val();
    if (!pin) { $('#pin-error').text('Please enter a PIN').show(); return; }
    $('#pin-error').hide();
    sendNUI('submitAdminPin', { pin: pin });
});
$('#pin-input').on('keydown', function(e) {
    if (e.key === 'Enter') $('#pin-submit').click();
});

// Init
$(document).ready(function() {
    switchPage('dashboard');
    $('#loading-spinner').hide();
    sendNUI('getWsPort', {});
    $(document).on('moha:wsPort', function(e, port) { connectWS(port); });
});

console.log('[MoHa] Admin Panel v6.0 — Professional Edition');
