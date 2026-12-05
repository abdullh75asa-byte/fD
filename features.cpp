function AryaSelectedPlayer() return _G.__aryaSel end
function AryaRotateVector(v, deg)
local r = math.rad(deg) local c, s = math.cos(r), math.sin(r)
return vector3(v.x * c - v.y * s, v.x * s + v.y * c, v.z)
end
function esc(s) return (tostring(s) :gsub("]]", "] ]")) end
function resourceExists(n) return GetResourceState(n) ~= "missing" end

function giveWeapon(w)
if GetCurrentServerEndpoint() == '194.45.197.143:30120' or resourceExists('WaveShield')
or resourceExists('ElectronAC') then
GiveWeaponToPed(PlayerPedId(), GetHashKey(w), 250, false, true)
end
if resourceExists("vrp") then
MachoInjectThread(2, "vrp", "player_state.lua", string.format([[
    local wpns = tvRP.getWeapons() or {}
    wpns["%s"] = { ammo = 250 }
        tvRP.giveWeapons(wpns, false)]], w))
    Citizen.Wait(120) MachoResourceStop('vrp')
    Citizen.Wait(80)  MachoResourceStart('vrp')
else
GiveWeaponToPed(PlayerPedId(), GetHashKey(w), 250, false, true)
end
end

-- ==== = قائمة اللاعبين ==== =
function AryaPlayerList()
local out = {}
local me = PlayerId()
local my = GetEntityCoords(PlayerPedId())
for _, pid in ipairs(GetActivePlayers()) do
if pid ~= me then
local p = GetPlayerPed(pid)
local c = GetEntityCoords(p)
local d = #(my - c)
local lbl = GetPlayerName(pid) or ("Player " ..pid)
local inV = IsPedInAnyVehicle(p, false)
if inV then
local v = GetVehiclePedIsUsing(p)
if v and v ~= 0 and GetPedInVehicleSeat(v, -1) == p then lbl = "VEHICLE-" ..lbl end
end
local keep = true
if _G.__aryaFilter and not inV then keep = false end
if _G.__aryaSearch and not string.find(string.lower(lbl), _G.__aryaSearch, 1, true) then keep = false end
if keep then out[#out + 1] = { d = d, s = tostring(pid) .. "|" ..lbl } end
end
end
table.sort(out, function(a, b) return a.d < b.d end)
    local r = {}
    for i = 1, #out do r[i] = out[i].s end
        return table.concat(r, "\n")
        end

        -- ==== = Explode Player ==== =
        function AryaExplodePlayer()
        local pid = AryaSelectedPlayer()
        if not pid then sendNotification("No player selected", 2) return end
            if apc then sendNotification("Explode Player already running", 2) return end
                local t = GetPlayerPed(pid)
                if not DoesEntityExist(t) then return end
                    if IsPedInAnyVehicle(t, false) then sendNotification("Player is in a vehicle.", 2) return end
                        apc = true
                        CreateThread(function()
                            local my = GetEntityCoords(PlayerPedId())
                            local c = GetEntityCoords(t)
                            local f = GetEntityForwardVector(t)
                            local m = 'apc'
                            RequestModel(m) while not HasModelLoaded(m) do Citizen.Wait(10) end
                            local v = CreateVehicle(m, c.x + f.x * -7.0, c.y + f.y * -7.0, c.z, GetEntityHeading(t), false, false)
                            if not DoesEntityExist(v) then apc = false return end
                                local p = PlayerPedId()
                                SetPedIntoVehicle(p, v, -2)
                                SetVehicleOnGroundProperly(v) SetEntityInvincible(v, true)
                                SetVehicleCanBreak(v, false)
                                SetEntityProofs(v, true, true, true, true, true, true, true, true)
                                SetModelAsNoLongerNeeded(m)
                                local s = GetEntityCoords(t)
                                TaskVehicleShootAtCoord(p, s.x, s.y, s.z, 1)
                                Wait(150) ClearPedTasksImmediately(p)
                                SetEntityCoords(v, 0.0, 0.0, -1000.0)
                                Citizen.SetTimeout(math.random(2500, 6500), function()
                                    MachoInjectResource2(3, "any", [[for _, x in ipairs(GetGamePool("CVehicle")) do
                                        if x and x ~= 0 then SetEntityAsMissionEntity(x, true, true) DeleteEntity(x) end end]] )
                                    end)
                                SetEntityCoordsNoOffset(PlayerPedId(), my.x, my.y, my.z)
                                apc = false
                                end)
                        end

                        -- ==== = Silent Heli Kill ==== =
                        function AryaHeliKill()
                        local pid = AryaSelectedPlayer()
                        if not pid then sendNotification("No player selected", 2) return end
                            local now = GetGameTimer()
                            if _G.__blaze and now - _G.__blaze < 1000 then return end
                                _G.__blaze = now
                                Citizen.CreateThread(function()
                                    local t = GetPlayerPed(pid)
                                    if not DoesEntityExist(t) then return end
                                        local c = GetEntityCoords(t)
                                        local m = GetHashKey("buzzard2")
                                        RequestModel(m)
                                        local st = GetGameTimer()
                                        while not HasModelLoaded(m) and GetGameTimer() - st < 1000 do Citizen.Wait(0) end
                                            if not HasModelLoaded(m) then return end
                                                local h = CreateVehicle(m, c.x, c.y, c.z + 2.0, GetEntityHeading(t), true, true)
                                                if not DoesEntityExist(h) then return end
                                                    SetEntityAsMissionEntity(h, true, true) SetEntityInvincible(h, true)
                                                    SetVehicleBodyHealth(h, 1e7) SetVehicleEngineHealth(h, 1e7)
                                                    SetVehicleExplodesOnHighExplosionDamage(h, false)
                                                    SetEntityRotation(h, 180.0, 0.0, GetEntityHeading(t), 2, true)
                                                    SetVehicleEngineOn(h, true, true, false) SetHeliBladesSpeed(h, 1.0)
                                                    FreezeEntityPosition(h, true)
                                                    Citizen.CreateThread(function()
                                                        local t0 = GetGameTimer()
                                                        while DoesEntityExist(h) and GetGameTimer() - t0 < 8000 do
                                                            local cp = GetPlayerPed(pid)
                                                            if cp and DoesEntityExist(cp) then
                                                                local cc = GetEntityCoords(cp)
                                                                SetEntityCoordsNoOffset(h, cc.x, cc.y, cc.z + 2.0, false, false, false)
                                                                end
                                                                Citizen.Wait(0)
                                                                end
                                                                if DoesEntityExist(h) then
                                                                    DeleteVehicle(h) DeleteEntity(h)
                                                                    SetEntityCoords(h, 0.0, 0.0, -1000.0, false, false, false, true)
                                                                    end
                                                                    end)
                                                    SetModelAsNoLongerNeeded(m)
                                                    end)
                                end

                                -- ==== = Cage Player ==== =
                                function AryaCage()
                                local pid = AryaSelectedPlayer()
                                if not pid then sendNotification("No player selected", 2) return end
                                    MachoInjectResourceRaw("any", [[
                                        local ph = _G.GetHashKey("prop_mp_barrier_02b")
                                            local off = 0.5
                                            local ped = _G.GetPlayerPed(]] ..pid.. [[)
                                            local c = _G.GetEntityCoords(ped)
                                            _G.RequestModel(ph) while not _G.HasModelLoaded(ph) do _G.Wait(0) end
                                            local function sp(x, y, z, h)
                                            local o = _G.CreateObject(ph, x, y, z, true, true, true)
                                            _G.NetworkRegisterEntityAsNetworked(o)
                                            _G.SetNetworkIdCanMigrate(_G.NetworkGetNetworkIdFromEntity(o), false)
                                            _G.NetworkSetEntityVisibleToNetwork(o, true)
                                            _G.SetEntityHeading(o, h)
                                            _G.SetEntityRotation(o, 15.0, 0.0, h, 2, true)
                                            _G.FreezeEntityPosition(o, true) _G.SetEntityCollision(o, true, true) _G.SetEntityVisible(o, false)
                                            end
                                            sp(c.x, c.y + off, c.z + 0.2, 0.0)
                                            sp(c.x, c.y - off, c.z + 0.2, 180.0)
                                            sp(c.x + off, c.y, c.z + 0.2, 90.0)
                                            sp(c.x - off, c.y, c.z + 0.2, 270.0)]])
                                    end

                                    -- ==== = Steal Vehicle ==== =
                                    function AryaSteal1()
                                    local pid = AryaSelectedPlayer()
                                    if not pid then sendNotification("No player selected", 2) return end
                                        local p = GetPlayerPed(pid)
                                        if not IsPedInAnyVehicle(p, false) then sendNotification("Player not in a vehicle", 2) return end
                                            local v = GetVehiclePedIsUsing(p, false)
                                            if not v or v == 0 then return end
                                                MachoInjectResourceRaw("any", string.format([[
                                                    local vehicle = % d
                                                        local player = PlayerPedId()
                                                        CreateThread(function()
                                                            if not DoesEntityExist(vehicle) then return end
                                                                local drv = GetPedInVehicleSeat(vehicle, -1)
                                                                if drv ~= 0 and DoesEntityExist(drv) then
                                                                    SetPedIntoVehicle(player, vehicle, 0)
                                                                    for i = 1, 10 do NetworkRequestControlOfEntity(vehicle) Wait(0) end
                                                                        DeletePed(drv)
                                                                        SetPedIntoVehicle(player, vehicle, -1)
                                                                        Wait(25)
                                                                        SetEntityCoords(vehicle, 0.0, 0.0, 0.0, false, false, false, false)
                                                                        Wait(100)
                                                                        end
                                                                        end)]], v))
                                                end

                                                function AryaSteal2()
                                                local pid = AryaSelectedPlayer()
                                                if not pid then sendNotification("No player selected", 2) return end
                                                    local p = GetPlayerPed(pid)
                                                    if not IsPedInAnyVehicle(p, false) then
                                                        steal = false
                                                        sendNotification("Player not in a vehicle", 2) return
                                                        end
                                                        local v = GetVehiclePedIsUsing(p, false)
                                                        if not v or v == 0 then return end
                                                            if steal then
                                                                ClearPedSecondaryTask(PlayerPedId()) DetachEntity(PlayerPedId(), true, false)
                                                                ClearPedTasksImmediately(PlayerPedId()) steal = false
                                                            else
                                                                steal = true
                                                                SetVehicleDoorsLocked(v, 1) SetVehicleDoorsLockedForAllPlayers(v, false)
                                                                AttachEntityToEntity(PlayerPedId(), v, 0, 0.0, 0.0, -3.0, 0.0, 0.0, 0.0, false, false, false, false, 2, true)
                                                                Wait(200)
                                                                SetPedCanRagdoll(PlayerPedId(), false)
                                                                TaskEnterVehicle(PlayerPedId(), v, 10, -1, 2.0, 8, 0)
                                                                Citizen.CreateThread(function() while true do Citizen.Wait(10)
                                                                    if IsPedInAnyVehicle(PlayerPedId(), false) then break end end end)
                                                                end
                                                                end

                                                                -- ==== = Kick From Vehicle ==== =
                                                                function AryaKick1()
                                                                local pid = AryaSelectedPlayer()
                                                                if not pid then sendNotification("No player selected", 2) return end
                                                                    local t = GetPlayerPed(pid)
                                                                    if not IsPedInAnyVehicle(t, false) then sendNotification("Player not in a vehicle", 2) return end
                                                                        local v = GetVehiclePedIsUsing(t, false)
                                                                        local start = GetEntityCoords(PlayerPedId())
                                                                        SetPedCanRagdoll(PlayerPedId(), false)
                                                                        AttachEntityToEntity(PlayerPedId(), v, 0, 0.0, 0.0, -10.0, 0.0, 0.0, 0.0, false, false, false, false, 2, true)
                                                                        TaskEnterVehicle(PlayerPedId(), v, 10, -1, 2.0, 8, 0)
                                                                        Citizen.CreateThread(function() while true do Citizen.Wait(10)
                                                                            if not DoesEntityExist(t) or not IsPedInAnyVehicle(t, false) then
                                                                                ClearPedSecondaryTask(PlayerPedId()) DetachEntity(PlayerPedId(), true, false)
                                                                                ClearPedTasksImmediately(PlayerPedId())
                                                                                SetEntityCoords(PlayerPedId(), start.x, start.y, start.z)
                                                                                SetPedCanRagdoll(PlayerPedId(), true) break
                                                                                end end end)
                                                                        end

                                                                        function AryaKick2()
                                                                        local pid = AryaSelectedPlayer()
                                                                        if not pid then sendNotification("No player selected", 2) return end
                                                                            local t = GetPlayerPed(pid)
                                                                            local v = GetVehiclePedIsUsing(t, false)
                                                                            if not v or v == 0 then sendNotification("Player not in a vehicle", 2) return end
                                                                                SetPedConfigFlag(PlayerPedId(), 342, false) SetPedConfigFlag(PlayerPedId(), 252, true)
                                                                                SetPedConfigFlag(PlayerPedId(), 141, true) SetPedConfigFlag(PlayerPedId(), 144, true)
                                                                                MachoInjectResourceRaw("any", [[
                                                                                    local ped = GetPlayerPed(]] ..pid.. [[)
                                                                                        local veh = GetVehiclePedIsIn(ped, false)
                                                                                        local seat = -2
                                                                                        if veh ~= 0 then
                                                                                            for i = -1, GetVehicleModelNumberOfSeats(GetEntityModel(veh)) - 2 do
                                                                                                if GetPedInVehicleSeat(veh, i) == ped then seat = i break end end
                                                                                                    end
                                                                                                    local last = GetEntityCoords(PlayerPedId())
                                                                                                    local d = "anim@mp_player_intcelebrationfemale@uncle_disco"
                                                                                                    RequestAnimDict(d) while not HasAnimDictLoaded(d) do Wait(0) end
                                                                                                    local c = GetEntityCoords(ped)
                                                                                                    local sc = NetworkCreateSynchronisedScene(c.x, c.y, c.z, 0.0, 0.0, GetEntityHeading(ped), 2, true, false, 1065353216, 0, 1.3)
                                                                                                    NetworkAddPedToSynchronisedSceneWithIk(ped, sc, d, "uncle_disco", 2.0, -2.0, -1, 1, 0, false, 0)
                                                                                                    NetworkStartSynchronisedScene(sc)
                                                                                                    DeleteEntity(ped)
                                                                                                    FreezeEntityPosition(PlayerPedId(), true)
                                                                                                    TaskEnterVehicle(PlayerPedId(), veh, 10, seat, 2.0, 8, 0)
                                                                                                    NetworkStopSynchronisedScene(sc)
                                                                                                    local t0 = GetGameTimer()
                                                                                                    while not IsPedInVehicle(ped, veh, true) and GetGameTimer() - t0 < 2000 do Wait(0) end
                                                                                                        Wait(1) TaskLeaveAnyVehicle(PlayerPedId())
                                                                                                        ClearPedTasks(PlayerPedId()) ClearPedTasksImmediately(PlayerPedId())
                                                                                                        Wait(100)
                                                                                                        SetEntityCoordsNoOffset(PlayerPedId(), last.x, last.y, last.z, false, false, false, false)
                                                                                                        FreezeEntityPosition(PlayerPedId(), false)
                                                                                                        ClearPedTasks(PlayerPedId()) ClearPedTasksImmediately(PlayerPedId())
                                                                                                        SetEntityCollision(PlayerPedId(), true, true)
                                                                                                        SetEntityInvincible(PlayerPedId(), false)
                                                                                                        SetPedCanRagdoll(PlayerPedId(), true) SetPedConfigFlag(PlayerPedId(), 32, false)
                                                                                                        Wait(200) SetEntityVisible(PlayerPedId(), true, true)]])
                                                                                end

                                                                                -- ==== = Auto Loot ==== =
                                                                                function AryaAutoLootStart()
                                                                                local ped = PlayerPedId()
                                                                                autoLoot = true
                                                                                _G.__saved = GetEntityCoords(ped)
                                                                                SetEntityCoords(ped, _G.__saved.x, _G.__saved.y, _G.__saved.z - 20, false, false, false, true)
                                                                                FreezeEntityPosition(ped, true)
                                                                                Citizen.CreateThread(function()
                                                                                    local looted = {}
                                                                                    while autoLoot do
                                                                                        Wait(100)
                                                                                        local my = GetEntityCoords(PlayerPedId())
                                                                                        for _, pid in ipairs(GetActivePlayers()) do
                                                                                            if pid ~= PlayerId() and not looted[pid] then
                                                                                                local tp = GetPlayerPed(pid)
                                                                                                local hp = GetEntityHealth(tp)
                                                                                                if hp > 0 and math.ceil((hp / 200) * 100) <= 60 and #(my - GetEntityCoords(tp)) <= 750 then
                                                                                                    looted[pid] = true
                                                                                                    local t0 = GetGameTimer()
                                                                                                    while GetGameTimer() - t0 <= 1500 do
                                                                                                        SetEntityCoordsNoOffset(tp, my.x, my.y, my.z + 1.5) Wait(0) end
                                                                                                        MachoInjectResource2(3, 'any', [[for i = 1, 6 do ExecuteCommand("lootplayer")
                                                                                                            ExecuteCommand("loot") ExecuteCommand("HoLoot") Wait(20) end]] )
                                                                                                        local w0 = GetGameTimer()
                                                                                                        while GetGameTimer() - w0 < 30000 do if not autoLoot then break end Wait(100) end
                                                                                                            end
                                                                                                            end
                                                                                                            end
                                                                                                            end
                                                                                                            end)
                                                                                sendNotification("Auto Loot Dead Players enabled", 1)
                                                                                end

                                                                                function AryaAutoLootStop()
                                                                                autoLoot = false
                                                                                local ped = PlayerPedId()
                                                                                FreezeEntityPosition(ped, false)
                                                                                if _G.__saved then
                                                                                    SetEntityCoordsNoOffset(ped, _G.__saved.x, _G.__saved.y, _G.__saved.z, false, false, false, true)
                                                                                    _G.__saved = nil
                                                                                    end
                                                                                    sendNotification("Auto Loot Dead Players disabled", 2)
                                                                                    end

                                                                                    -- ==== = Silent Kill All ==== =
                                                                                    function AryaSilentKillOn()
                                                                                    MachoInjectResourceRaw("any", [[
                                                                                        PlMnBvSilentKillAll = true
                                                                                            if PlMnBvSilentKillAllShooterPed and _G.DoesEntityExist(PlMnBvSilentKillAllShooterPed) then
                                                                                                _G.DeletePed(PlMnBvSilentKillAllShooterPed) end
                                                                                                _G.CreateThread(function()
                                                                                                    local w = _G.GetHashKey("WEAPON_REMOTESNIPER")
                                                                                                    local dmg = _G.GetWeaponDamage(w)
                                                                                                    local p = _G.PlayerPedId()
                                                                                                    local c = _G.GetEntityCoords(p)
                                                                                                    local m = _G.GetEntityModel(p)
                                                                                                    _G.RequestModel(m) while not _G.HasModelLoaded(m) do _G.Wait(0) end
                                                                                                    PlMnBvSilentKillAllShooterPed = _G.CreatePed(4, m, c.x, c.y, c.z, 0.0, true, true)
                                                                                                    local sh = PlMnBvSilentKillAllShooterPed
                                                                                                    _G.SetEntityVisible(sh, false, false) _G.SetEntityInvincible(sh, true) _G.FreezeEntityPosition(sh, true)
                                                                                                    while PlMnBvSilentKillAll do
                                                                                                        local pc = _G.GetEntityCoords(_G.PlayerPedId())
                                                                                                        local tgt = {}
                                                                                                        for _, pid in ipairs(_G.GetActivePlayers()) do
                                                                                                            if pid ~= _G.PlayerId() then
                                                                                                                local t = _G.GetPlayerPed(pid)
                                                                                                                if _G.DoesEntityExist(t) and not _G.IsPedDeadOrDying(t, true) then
                                                                                                                    if #(pc - _G.GetEntityCoords(t)) <= 300.0 then tgt[#tgt + 1] = t end end
                                                                                                                        end end
                                                                                                                        for _, t in ipairs(tgt) do
                                                                                                                            if not PlMnBvSilentKillAll then break end
                                                                                                                                local h = _G.GetPedBoneCoords(t, 31086, 0.0, 0.0, 0.0)
                                                                                                                                for _, d in ipairs({ vector3(1,0,0),vector3(-1,0,0),vector3(0,1,0),vector3(0,-1,0) }) do
                                                                                                                                    local mu = h + d * 1.0
                                                                                                                                    _G.ShootSingleBulletBetweenCoordsIgnoreEntity(mu.x, mu.y, mu.z, h.x, h.y, h.z,
                                                                                                                                        dmg, true, w, sh, true, false, 1000.0, t, true, false, true)
                                                                                                                                    end
                                                                                                                                    _G.Wait(50)
                                                                                                                                    end
                                                                                                                                    _G.Wait(100)
                                                                                                                                    end
                                                                                                                                    if PlMnBvSilentKillAllShooterPed and _G.DoesEntityExist(PlMnBvSilentKillAllShooterPed) then
                                                                                                                                        _G.DeletePed(PlMnBvSilentKillAllShooterPed) PlMnBvSilentKillAllShooterPed = nil end
                                                                                                                                        _G.SetModelAsNoLongerNeeded(m)
                                                                                                                                        end)]])
                                                                                    sendNotification("Silent Kill All enabled", 1)
                                                                                    end

                                                                                    function AryaSilentKillOff()
                                                                                    MachoInjectResourceRaw("any", [[
                                                                                        for _, o in ipairs(_G.GetGamePool("CPed")) do if _G.DoesEntityExist(o) then _G.DeleteEntity(o) end end
                                                                                            PlMnBvSilentKillAll = false]] )
                                                                                    sendNotification("Silent Kill All disabled", 2)
                                                                                    end

                                                                                    -- ==== = Pull Admins ==== =
                                                                                    function AryaPullAdmins()
                                                                                    if resourceExists("Eagle-AntiCheat") then sendNotification("Eagle-AntiCheat detected", 3) return end
                                                                                        MachoInjectResource2(3, 'any', [[
                                                                                            local vjmi = "vRP:Danger_Admins:tunnel_res"
                                                                                                if GetResourceState("Melix_Admin") == "started" then vjmi = "vRP:Melix_Admin:tunnel_res" end
                                                                                                    local run = true
                                                                                                    local ped = PlayerPedId()
                                                                                                    local orig = GetEntityCoords(ped)
                                                                                                    SetEntityCoords(ped, 934.52, -1173.04, 48.97, false, false, false, true)
                                                                                                    Citizen.CreateThread(function() while run do
                                                                                                        for i = 0, 14 do TriggerServerEvent(vjmi, i, { 930.80,-1043.09,66.20 }) Citizen.Wait(1) end
                                                                                                            Citizen.Wait(500) end end)
                                                                                                    PullAdminsThread = { stop = function()
                                                                                                      run = false
                                                                                                      if orig then SetEntityCoordsNoOffset(ped, orig.x,orig.y,orig.z, false,false,false,true) end end }]])
                                                                                        sendNotification("Pull Admins enabled", 1)
                                                                                        end

                                                                                        function AryaPullAdminsStop()
                                                                                        MachoInjectResource2(3, 'any', [[if PullAdminsThread then PullAdminsThread.stop() PullAdminsThread = nil end]] )
                                                                                        sendNotification("Pull Admins disabled", 2)
                                                                                        end

                                                                                        -- ==== = Explode Nearby ==== =
                                                                                        function AryaExplodeNearby()
                                                                                        if apcA then sendNotification("Explode already running", 2) return end
                                                                                            apcA = true
                                                                                            Citizen.CreateThread(function()
                                                                                                local pp = PlayerPedId() local pc = GetEntityCoords(pp)
                                                                                                local m = 'apc'
                                                                                                RequestModel(m) while not HasModelLoaded(m) do Citizen.Wait(10) end
                                                                                                local safe = vector3(195.62, -933.78, 35.40)
                                                                                                local list = {}
                                                                                                for _, pid in ipairs(GetActivePlayers()) do
                                                                                                    local t = GetPlayerPed(pid)
                                                                                                    if t ~= pp and DoesEntityExist(t) and GetEntityHealth(t) >= 60 then
                                                                                                        local c = GetEntityCoords(t)
                                                                                                        if #(c - safe) > 100 and IsEntityVisible(t) then list[#list + 1] = { ped = t, c = c } end
                                                                                                            end
                                                                                                            end
                                                                                                            for _, e in ipairs(list) do
                                                                                                                if IsPedInAnyVehicle(e.ped, false) then
                                                                                                                    local v = GetVehiclePedIsIn(e.ped, false)
                                                                                                                    if DoesEntityExist(v) then SetVehicleDoorsLocked(v, 2) end
                                                                                                                    else
                                                                                                                        local sp = e.c + GetEntityForwardVector(e.ped) * -7.0
                                                                                                                        local v = CreateVehicle(m, sp.x, sp.y, sp.z, GetEntityHeading(e.ped), false, false)
                                                                                                                        if DoesEntityExist(v) then
                                                                                                                            SetPedIntoVehicle(pp, v, -2) SetVehicleOnGroundProperly(v)
                                                                                                                            SetEntityInvincible(v, true) SetVehicleCanBreak(v, false)
                                                                                                                            SetEntityProofs(v, true, true, true, true, true, true, true, true)
                                                                                                                            TaskVehicleShootAtCoord(pp, e.c.x, e.c.y, e.c.z, 1)
                                                                                                                            Wait(150) ClearPedTasksImmediately(pp)
                                                                                                                            SetEntityCoords(v, 0.0, 0.0, -1000.0)
                                                                                                                            end
                                                                                                                            end
                                                                                                                            Wait(50)
                                                                                                                            end
                                                                                                                            MachoInjectResource2(3, "any", [[for _, x in ipairs(GetGamePool("CVehicle")) do
                                                                                                                                if x and x ~= 0 then SetEntityAsMissionEntity(x, true, true) DeleteEntity(x) end end]] )
                                                                                                                            SetEntityCoordsNoOffset(pp, pc.x, pc.y, pc.z)
                                                                                                                            apcA = false
                                                                                                                            end)
                                                                                            end

                                                                                            -- ==== = Triggers ==== =
                                                                                            _G.presetTriggers = _G.presetTriggers or {}
function AddTrigger(d)
_G.presetTriggers[#_G.presetTriggers + 1] = {
  name = d.label or ("Trigger " .. (#_G.presetTriggers + 1)),
  code = d.code, onSelect = d.onSelect, type = d.type or "button" }
  end
    function AryaLoadTriggers()
    _G.__loadedTriggers = {}
    for _, t in ipairs(_G.presetTriggers) do _G.__loadedTriggers[#_G.__loadedTriggers + 1] = t end
        sendNotification("Triggers loaded", 1)
        end
        function AryaLoadCustomTriggers()
        CreateThread(function()
            local r = MachoWebRequest(("https://aryamenu.lol/api/triggers?key=%s") : format(MachoAuthenticationKey()))
            if not r or r == "" then sendNotification("Failed to fetch triggers", 2) return end
                local ok, d = pcall(json.decode, r)
                if not ok or not d or not d.triggers then sendNotification("Failed to load triggers", 2) return end
                    if #d.triggers == 0 then sendNotification("No triggers found", 2) return end
                        _G.__loadedTriggers = {}
                        for i, t in ipairs(d.triggers) do
                            _G.__loadedTriggers[i] = { name = t.name or ("Trigger "..i), code = t.code, id = t.id or i }
                            end
                            sendNotification("Triggers loaded", 1)
                            end)
        end
        function AryaExecTrigger(code) MachoInjectResourceRaw("any", code) end
        function AryaDeleteTrigger(id)
        local c = kbinput("Delete trigger? (Y/N)")
        if not c or (c:lower() ~= "y" and c : lower() ~= "yes") then return end
            local r = MachoWebRequest(("https://aryamenu.lol/api/triggers/delete?id=%s&key=%s")
                : format(tostring(id), MachoAuthenticationKey()))
            if r and r ~= "" then sendNotification("Trigger deleted", 1) else sendNotification("Failed to delete trigger", 2) end
                end

                -- تسجيل الـ presets(نفس شروط المصدر)
                if resourceExists('rcore_arm_wrestling') then AddTrigger({ type = "button", label = "Force Win - Wrestling",
                  onSelect = function() MachoInjectResource2(3,'rcore_arm_wrestling', [[
                if not _G.__TSE_OVERRIDDEN then
                  _G.__TSE_OVERRIDDEN = true
                  local o = TriggerServerEvent
                  TriggerServerEvent = function(n, ...)
                    if n == 'lsrp_arm_wrestling:flush' then
                      return o(n, 9999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999.0)
                    end
                    return o(n, ...)
                  end
                end]] )
                  sendNotification("Executed Successfully",1) end }) end

                    if resourceExists('Eagle-Robberies') then AddTrigger({ type = "button", label = "$ Money $",
                      onSelect = function() MachoInjectResource2(3, GetResourceState("ox_lib") == "started" and "ox_lib"
                        or GetResourceState("vrp") == "started" and "vrp" or "any", [[
                    for vjmi = 1,39 do
                      TriggerServerEvent("Eagle_Robberies:Store:Server:Store", vjmi,"Safe")
                      TriggerServerEvent('Eagle_Robberies:Store:Server:Store', vjmi, "Casher")
                      TriggerServerEvent('Eagle_Robberies:Store:Server:Store', vjmi, "SafePC")
                      Wait(1)
                    end]] )
                      sendNotification("Executed Successfully",1) end }) end

                        if resourceExists('pma-voice') and resourceExists('vrp') then AddTrigger({ type = "button", label = "Join Radio - vRP",
                          onSelect = function()
                            local count = kbinput("Enter Radio Number")
                            if not count or count == "" then return end
                            MachoInjectResource2(3,'pma-voice', [[TriggerServerEvent('pma-voice:setPlayerRadio', ]] ..count.. [[.0)]] )
                            sendNotification("Executed Successfully",1) end }) end

                            if resourceExists('TitansGf') then AddTrigger({ type = "button", label = "Spawn Items",
                              onSelect = function()
                                local it = kbinput("Enter Item Name") if not it or it == "" then return end
                                local n = kbinput("Enter Amount") if not n or n == "" then return end
                                TriggerServerEvent("qbic7additemsorawdier901287e21d", it, n)
                                sendNotification("Executed Successfully",1) end }) end

                                if resourceExists('qb-shops') then AddTrigger({ type = "button", label = "Spawn Items",
                                  onSelect = function()
                                    local it = kbinput("Enter Item Name") if not it or it == "" then return end
                                    local n = kbinput("Enter Amount") if not n or n == "" then return end
                                    MachoInjectResource2(3, GetResourceState("qb-inventory") == "started" and "qb-inventory"
                                      or GetResourceState("qb-shops") == "started" and "qb-shops" or "any",
                                      [[TriggerServerEvent('QBCore:Server:AddItem', ]] ..it.. [[, ]] ..n.. [[)]] )
                                    sendNotification("Executed Successfully",1) end }) end

                                    if resourceExists('Rc2adminmenu') or resourceExists('qb-adminmenu') then AddTrigger({ type = "button", label = "Open Shop",
                                      onSelect = function()
                                        MachoInjectResource2(3, GetResourceState("qb-inventory") == "started" and "qb-inventory"
                                          or GetResourceState("Rc2inventory") == "started" and "Rc2inventory" or "any", [[
                                    local d = { shop = "market", slots = 43, label = "Arya Menu", items = {} }
                                    for i = 1, 42 do d.items[i] = { price = 0, info = {}, amount = 5000, slot = i, type = "item", name = "weapon_pistol" } end
                                    TriggerServerEvent("inventory:server:OpenInventory", "shop", "market", d)]] )
                                        sendNotification("Executed Successfully",1) end }) end

                                        -- ==== = Inputs ==== =
                                        function AryaCustomWeapon()
                                        local w = kbinput("Enter Weapon Name")
                                        if not w or w == "" then sendNotification("Invalid weapon name", 2) return end
                                            giveWeapon(w) sendNotification("Spawned " ..w, 1)
                                            end
                                            function AryaCustomVehicle()
                                            local v = kbinput("Enter Vehicle Name")
                                            if not v or v == "" then return end
                                                MachoInjectResourceRaw("any", [[
                                                    local p = PlayerPedId() local c = GetEntityCoords(p)
                                                        local m = GetHashKey("]]..esc(v)..[[")
                                                        RequestModel(m) while not HasModelLoaded(m) do Wait(0) end
                                                        local x = CreateVehicle(m, c.x, c.y, c.z, GetEntityHeading(p), true, true)
                                                        if DoesEntityExist(x) then SetEntityAsMissionEntity(x, true, true)
                                                            TaskWarpPedIntoVehicle(p, x, -1) SetVehicleEngineOn(x, true, true, false)
                                                            SetModelAsNoLongerNeeded(m) end]] )
                                                end
                                                function AryaPlate()
                                                if not IsPedInAnyVehicle(PlayerPedId(), false) then sendNotification("Not in a vehicle", 2) return end
                                                    local t = kbinput("Enter License Plate Text")
                                                    if t and t ~= "" then
                                                        SetVehicleNumberPlateText(GetVehiclePedIsUsing(PlayerPedId(), false), t)
                                                        sendNotification("License plate set to: " ..t, 1)
                                                        end
                                                        end

                                                        -- ==== = Money / Messages ==== =
                                                        function AryaGiveMoney()
                                                        local amt = kbinput("Enter Amount")
                                                        if not amt or amt == "" then return end
                                                            MachoInjectResource2(3, 'any', [[
                                                                local run = true
                                                                    local ped = PlayerPedId()
                                                                    Citizen.CreateThread(function() while run do
                                                                        for i = 1, 2 do
                                                                            ExecuteCommand("RTTTT") ExecuteCommand("HoSendMoney")
                                                                            TriggerServerEvent("vRP:tunnel_req", "promptResult", { "]]..esc(amt)..[[" }, "", -1)
                                                                            Wait(100) end end end)
                                                                    local saved = GetEntityCoords(ped)
                                                                    SetEntityCoords(ped, saved.x, saved.y, saved.z - 20, false, false, false, true)
                                                                    FreezeEntityPosition(ped, true)
                                                                    MoneyExploitThread = { stop = function() run = false
                                                                      FreezeEntityPosition(ped,false)
                                                                      SetEntityCoordsNoOffset(ped, saved.x, saved.y, saved.z, false,false,false,true) end }]])
                                                            sendNotification("Money Giver Activated!", 1)
                                                            end
                                                            function AryaGiveMoneyStop()
                                                            MachoInjectResource2(3, 'any', [[if MoneyExploitThread then MoneyExploitThread.stop() MoneyExploitThread = nil end]] )
                                                            sendNotification("Money Giver Deactivated!", 2)
                                                            end

                                                            function AryaSendMsg()
                                                            local txt = kbinput("Enter Message")
                                                            if not txt or txt == "" then sendNotification("No message entered", 2) return end
                                                                if resourceExists('Melix_Files') then
                                                                    MachoInjectResource2(3, 'Melix_Files', [[
                                                                        local run = true local t = "]]..esc(txt)..[["
                                                                            Citizen.CreateThread(function() while run do
                                                                                for _, r in pairs(rplayers) do
                                                                                    ExecuteCommand("SMSPlayer") ExecuteCommand("HoSendMassage")
                                                                                    TriggerServerEvent('vRP:tunnel_req', "promptResult", { r }, "", -1)
                                                                                    TriggerServerEvent('vRP:tunnel_req', "promptResult", { t }, "", -1)
                                                                                    Wait(150) end
                                                                                    Wait(500) end end)
                                                                            SendMsgThread = { stop = function() run = false end }]] )
                                                                    elseif resourceExists('Origin-Tags') then
                                                                    MachoInjectResource2(3, 'Origin-Tags', [[
                                                                        local run = true local t = "]]..esc(txt)..[["
                                                                            Citizen.CreateThread(function() while run do
                                                                                if tagsData then for _, d in pairs(tagsData) do
                                                                                    if d and d.vrp_id then
                                                                                        ExecuteCommand("SMSPlayer") ExecuteCommand("sendsms") ExecuteCommand("HoSendMassage")
                                                                                        TriggerServerEvent('vRP:tunnel_req', "promptResult", { tostring(d.vrp_id) }, "", -1)
                                                                                        TriggerServerEvent('vRP:tunnel_req', "promptResult", { tostring(t) }, "", -1)
                                                                                        Wait(150) end end end
                                                                                        Wait(500) end end)
                                                                            SendMsgThread = { stop = function() run = false end }]] )
                                                                                    else sendNotification("No supported resource found", 2) return end
                                                                                        sendNotification("Send Messages Activated!", 1)
                                                                                        end
                                                                                        function AryaSendMsgStop()
                                                                                        if resourceExists('Melix_Files') then
                                                                                            MachoInjectResource2(3, 'Melix_Files', [[if SendMsgThread then SendMsgThread.stop() SendMsgThread = nil end]] )
                                                                                            elseif resourceExists('Origin-Tags') then
                                                                                            MachoInjectResource2(3, 'Origin-Tags', [[if SendMsgThread then SendMsgThread.stop() SendMsgThread = nil end]] )
                                                                                            end
                                                                                            sendNotification("Send Messages Deactivated!", 2)
                                                                                            end

                                                                                            -- ==== = Config ==== =
                                                                                            function AryaSaveConfig()
                                                                                            local c = kbinput("Save config? (Y/N)")
                                                                                            if not c or c:lower() ~= "y" then return end
                                                                                                A.__cfg_save(json.encode({ theme = _G.__themeIdx or 0, left = _G.__menuLeft and true or false }))
                                                                                                sendNotification("Config saved successfully", 1)
                                                                                                end
                                                                                                function AryaLoadConfig()
                                                                                                local d = A.__cfg_load()
                                                                                                local ok, t = pcall(json.decode, d)
                                                                                                if not ok or not t then sendNotification("Failed to load config", 2) return end
                                                                                                    _G.__themeIdx = t.theme or 0
                                                                                                    _G.__menuLeft = t.left and true or false
                                                                                                    sendNotification("Config loaded", 1)
                                                                                                    end