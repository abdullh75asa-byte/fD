#pragma once
// كل دالة هنا = body الـ onConfirm/onChange في AryaMenu.txt حرفيًا

namespace P {

    inline const char* NoClipOn = R"LUA(
noClipEnabled = true
Citizen.CreateThread(function()
    while noClipEnabled do
        Citizen.Wait(0)
        local ped = PlayerPedId()
        local entity = ped
        if IsPedInAnyVehicle(ped, false) then entity = GetVehiclePedIsUsing(ped) end
        FreezeEntityPosition(entity, true)
        SetEntityCollision(entity, false, false)
        local coords = GetEntityCoords(entity)
        local camRot = GetGameplayCamRot(2)
        local hr, pr = math.rad(camRot.z), math.rad(camRot.x)
        local forward = vector3(-math.sin(hr)*math.cos(pr), math.cos(hr)*math.cos(pr), math.sin(pr))
        local right = vector3(-forward.y, forward.x, 0)
        local mv = vector3(0,0,0)
        if IsControlPressed(0,32) then mv = mv + forward end
        if IsControlPressed(0,33) then mv = mv - forward end
        if IsControlPressed(0,34) then mv = mv + right end
        if IsControlPressed(0,35) then mv = mv - right end
        if IsControlPressed(0,22) then mv = mv + vector3(0,0,1) end
        if IsControlPressed(0,36) then mv = mv - vector3(0,0,1) end
        local speed = IsControlPressed(0,21) and noclipSpeed*5.0 or noclipSpeed
        SetEntityCoordsNoOffset(entity, coords.x+mv.x*speed, coords.y+mv.y*speed, coords.z+mv.z*speed, true,true,true)
        SetEntityHeading(entity, GetGameplayCamRelativeHeading() + GetEntityHeading(entity))
    end
    local ped = PlayerPedId()
    local entity = ped
    local inVeh = false
    if IsPedInAnyVehicle(ped,false) then entity = GetVehiclePedIsUsing(ped); inVeh = true end
    FreezeEntityPosition(entity, false)
    SetEntityCollision(entity, true, true)
    if inVeh then local v = GetEntityVelocity(entity); SetEntityVelocity(entity, v.x, v.y, -0.1) end
end)
)LUA";

    inline const char* NoClipOff = "noClipEnabled = false";

    inline const char* GodmodeOn = R"LUA(
godmode = true
sendNotification("Godmode enabled",1)
SetEntityInvincible(PlayerPedId(), true)
SetPedCanRagdoll(PlayerPedId(), false)
ClearPedBloodDamage(PlayerPedId())
SetEntityProofs(PlayerPedId(), true,true,true,true,true,true,true,true)
SetPedSuffersCriticalHits(PlayerPedId(), false)
SetPedArmour(PlayerPedId(), 100)
SetEntityHealth(PlayerPedId(), 200)
CreateThread(function() while godmode do Wait(50)
    if GetPedArmour(PlayerPedId()) < 100 then
        SetEntityHealth(PlayerPedId(), 200); SetPedArmour(PlayerPedId(), 100) end
end end)
)LUA";

    inline const char* GodmodeOff = R"LUA(
godmode = false
sendNotification("Godmode disabled",3)
SetEntityInvincible(PlayerPedId(), false)
SetPedCanRagdoll(PlayerPedId(), true)
SetEntityProofs(PlayerPedId(), false,false,false,false,false,false,false,false)
SetPedSuffersCriticalHits(PlayerPedId(), true)
)LUA";

    inline const char* Revive = R"LUA(
if resourceExists and resourceExists('Rc2adminmenu') or resourceExists and resourceExists('qb-adminmenu') then
  MachoInjectResourceRaw("any", [[TriggerEvent('hospital:client:Revive', PlayerPedId())]])
end
if resourceExists and resourceExists('esx_misc') then
  MachoInjectResourceRaw("esx_misc", [[
    local e={'esx_ambulancejob:reviveAXC4X23411','esx_ambulancejob:revive','esxambulancejob:RevivePlayer'}
    for _,v in ipairs(e) do TriggerEvent(v) end]])
end
if resourceExists and resourceExists('vrp') then
  SetPedArmour(PlayerPedId(),100); SetEntityHealth(PlayerPedId(),200)
end
)LUA";

    inline const char* TeleportWaypoint = R"LUA(
local blip = GetFirstBlipInfoId(8)
if blip ~= 0 and DoesBlipExist(blip) then
  local ped = PlayerPedId()
  local c = GetBlipInfoIdCoord(blip)
  local h = StartShapeTestRay(c.x,c.y,1000.0,c.x,c.y,-1000.0,1,ped,0)
  local _,hit,hc = GetShapeTestResult(h)
  local z = hit and hc.z or c.z
  if IsPedInAnyVehicle(ped,false) then
    SetEntityCoords(GetVehiclePedIsUsing(ped,false), c.x,c.y,z, false,false,false,true)
  else SetEntityCoords(ped, c.x,c.y,z, false,false,false,true) end
  sendNotification("Teleported to waypoint",1)
else sendNotification("No waypoint found",2) end
)LUA";

    inline const char* ClearTasks = "ClearPedTasksImmediately(PlayerPedId()) ClearPedSecondaryTask(PlayerPedId())";

    inline const char* NoRagdollOn = R"LUA(noRagdoll = true sendNotification("No Ragdoll enabled",1)
CreateThread(function() while noRagdoll do Wait(0) SetPedCanRagdoll(PlayerPedId(),false) end end))LUA";
    inline const char* NoRagdollOff = "noRagdoll = false sendNotification(\"No Ragdoll disabled\",2) SetPedCanRagdoll(PlayerPedId(), true)";

    inline const char* SuperJumpOn = R"LUA(superJumpLoop = true sendNotification("Super Jump enabled",1)
Citizen.CreateThread(function() while superJumpLoop do SetSuperJumpThisFrame(PlayerId()) Citizen.Wait(0) end end))LUA";
    inline const char* SuperJumpOff = "superJumpLoop = false sendNotification(\"Super Jump disabled\",3)";

    inline const char* StaminaOn = R"LUA(infiniteStamina = true sendNotification("Infinite Stamina enabled",1)
Citizen.CreateThread(function() while infiniteStamina do ResetPlayerStamina(PlayerId()) Citizen.Wait(0) end end))LUA";
    inline const char* StaminaOff = "infiniteStamina = false sendNotification(\"Infinite Stamina disabled\",3)";

    inline const char* FastRunOn = R"LUA(superSpeedLoop = true sendNotification("Fast Run & Swim enabled",1)
CreateThread(function() while superSpeedLoop do
  local p = PlayerPedId()
  SetRunSprintMultiplierForPlayer(PlayerId(),10.0)
  SetSwimMultiplierForPlayer(PlayerId(),10.0)
  SetPedMoveRateOverride(p,3.0)
  Citizen.Wait(0) end end))LUA";
    inline const char* FastRunOff = R"LUA(superSpeedLoop = false sendNotification("Fast Run & Swim disabled",3)
local p = PlayerPedId()
SetRunSprintMultiplierForPlayer(PlayerId(),1.0)
SetSwimMultiplierForPlayer(PlayerId(),1.0)
SetPedMoveRateOverride(p,1.0))LUA";

    inline const char* InvisibleOn = "sendNotification(\"Invisibilty Activated!\",1) SetEntityVisible(PlayerPedId(),false)";
    inline const char* InvisibleOff = "SetEntityVisible(PlayerPedId(),true) sendNotification(\"Invisibility disabled\",3)";

    inline const char* ClothesOn = R"LUA(
clothes = true
sendNotification("Fake Changing Clothes enabled",1)
local sets={{shirt=0,pants=1,shoes=0},{shirt=5,pants=3,shoes=2},{shirt=10,pants=5,shoes=7},{shirt=15,pants=7,shoes=10},{shirt=20,pants=9,shoes=12}}
local faces={{eyebrow=0,hair=0,beard=0},{eyebrow=1,hair=4,beard=1},{eyebrow=2,hair=6,beard=2},{eyebrow=3,hair=10,beard=3}}
local props={{hat=-1,glasses=-1},{hat=1,glasses=0},{hat=2,glasses=1},{hat=3,glasses=2}}
local function rc(t) return t[math.random(#t)] end
Citizen.CreateThread(function() while clothes do
  local ped = PlayerPedId()
  local c = rc(sets)
  SetPedComponentVariation(ped,11,c.shirt,0,2) Citizen.Wait(math.random(1000,2000))
  SetPedComponentVariation(ped,4,c.pants,0,2) Citizen.Wait(math.random(1000,2000))
  SetPedComponentVariation(ped,6,c.shoes,0,2) Citizen.Wait(math.random(1000,2000))
  local f = rc(faces)
  SetPedHeadOverlay(ped,2,f.eyebrow,1.0) Citizen.Wait(math.random(1000,1500))
  SetPedComponentVariation(ped,2,f.hair,0,2) Citizen.Wait(math.random(1000,1500))
  SetPedHeadOverlay(ped,1,f.beard,1.0) Citizen.Wait(math.random(1000,1500))
  local pr = rc(props)
  SetPedPropIndex(ped,0,pr.hat,0,true) Citizen.Wait(math.random(1000,1500))
  SetPedPropIndex(ped,1,pr.glasses,0,true) Citizen.Wait(math.random(5000,8000))
end end))LUA";
    inline const char* ClothesOff = "clothes = false sendNotification(\"Fake Changing Clothes disabled\",3)";

    inline const char* AntiCarryOn = R"LUA(antiCarry = true sendNotification("Anti-Carry enabled",1)
CreateThread(function() while antiCarry do Wait(0)
  if IsEntityPlayingAnim(PlayerPedId(),'nm','firemans_carry',33) then
    ClearPedSecondaryTask(PlayerPedId()); DetachEntity(PlayerPedId(),true,false) end
end end))LUA";
    inline const char* AntiCarryOff = "antiCarry = false sendNotification(\"Anti-Carry disabled\",3)";

    inline const char* AntiTeleportOn = R"LUA(
antiteleport = true
local last = GetEntityCoords(PlayerPedId())
sendNotification("Anti-Teleport enabled",1)
CreateThread(function() while antiteleport do Wait(0)
  local c = GetEntityCoords(PlayerPedId())
  if #(c-last) > 50.0 then
    SetEntityCoords(PlayerPedId(), last.x,last.y,last.z,false,false,false,false)
    sendNotification("Teleport detected",3)
  else last = c end
end end))LUA";
    inline const char* AntiTeleportOff = "antiteleport = false sendNotification(\"Anti-Teleport disabled\",3)";

    inline const char* SuperPunchOn = R"LUA(
sendNotification("Super Punch enabled",1)
MachoInjectResourceRaw("any", [[
superPunchActive = true
CreateThread(function()
  local pid = PlayerId() local dmg = 150.0 local w = GetHashKey("WEAPON_UNARMED")
  while superPunchActive do
    SetPlayerMeleeWeaponDamageModifier(pid,dmg)
    SetPlayerVehicleDamageModifier(pid,dmg)
    SetWeaponDamageModifier(w,dmg)
    Wait(0) end
  SetPlayerMeleeWeaponDamageModifier(pid,1.0)
  SetPlayerVehicleDamageModifier(pid,1.0)
  SetWeaponDamageModifier(w,1.0)
end)]])
)LUA";
    inline const char* SuperPunchOff = R"LUA(
sendNotification("Super Punch disabled",3)
MachoInjectResourceRaw("any", [[
superPunchActive = false
local pid = PlayerId() local w = GetHashKey("WEAPON_UNARMED")
SetPlayerMeleeWeaponDamageModifier(pid,1.0)
SetPlayerVehicleDamageModifier(pid,1.0)
SetWeaponDamageModifier(w,1.0)]])
)LUA";

    inline const char* TinyPedOn = "tinyped = true SetPedConfigFlag(PlayerPedId(),223,true) sendNotification(\"Tiny Ped enabled\",1)";
    inline const char* TinyPedOff = "SetPedConfigFlag(PlayerPedId(),223,false) sendNotification(\"Tiny Ped disabled\",3)";

    inline const char* LaserEyesOn = R"LUA(
laserEyesActive = true
Citizen.CreateThread(function() while laserEyesActive do Citizen.Wait(0)
  local ped = PlayerPedId()
  local cc = GetGameplayCamCoord() local cr = GetGameplayCamRot(2)
  local f = vector3(-math.sin(math.rad(cr.z))*math.cos(math.rad(cr.x)), math.cos(math.rad(cr.z))*math.cos(math.rad(cr.x)), math.sin(math.rad(cr.x)))
  local endp = vector3(cc.x+f.x*500.0, cc.y+f.y*500.0, cc.z+f.z*500.0)
  local l = GetPedBoneCoords(ped,25260,0.0,0.0,0.0)
  local r = GetPedBoneCoords(ped,17188,0.0,0.0,0.0)
  if IsDisabledControlPressed(0,38) then
    local w = GetHashKey("VEHICLE_WEAPON_GRANGER2_MG")
    ShootSingleBulletBetweenCoords(l.x,l.y,l.z,endp.x,endp.y,endp.z,100,true,w,ped,true,true,5000.0)
    ShootSingleBulletBetweenCoords(r.x,r.y,r.z,endp.x,endp.y,endp.z,100,true,w,ped,true,true,5000.0)
  end
end end))LUA";
    inline const char* LaserEyesOff = "laserEyesActive = false";

    inline const char* RandomOutfit = R"LUA(
local ped = PlayerPedId()
if not IsPedHuman(ped) then return end
for i=0,11 do
  local n = GetNumberOfPedDrawableVariations(ped,i)
  if n > 0 then
    local d = math.random(0,n-1)
    local t = math.random(0, GetNumberOfPedTextureVariations(ped,i,d)-1)
    SetPedComponentVariation(ped,i,d,t,2) end end
for i=0,7 do
  local n = GetNumberOfPedPropDrawableVariations(ped,i)
  if n > 0 then
    ClearPedProp(ped,i)
    local p = math.random(0,n-1)
    local t = math.random(0, GetNumberOfPedPropTextureVariations(ped,i,p)-1)
    SetPedPropIndex(ped,i,p,t,true)
  else ClearPedProp(ped,i) end end
)LUA";

    inline const char* SpectateOn = R"LUA(
isSpectating = true
local pid = AryaSelectedPlayer()
local t = GetPlayerPed(pid)
BypassCam()
Wait(0)
local pc = GetEntityCoords(t)
RequestCollisionAtCoord(pc.x,pc.y,pc.z)
local off = vector3(0.0,-3.5,1.5)
local pos = GetOffsetFromEntityInWorldCoords(t, off.x,off.y,off.z)
specCam = CreateCamWithParams("DEFAULT_SCRIPTED_CAMERA", pos.x,pos.y,pos.z, 0.0,0.0, GetEntityHeading(t), 70.0, false,false,2)
PointCamAtEntity(specCam, t, 0.0,0.0,0.5, true)
SetCamActive(specCam, true)
ClearFocus()
RenderScriptCams(true,true,0,false,false)
CreateThread(function() while specCam and DoesCamExist(specCam) do
  if not DoesEntityExist(t) then
    ClearFocus() RenderScriptCams(false,true,0,false,false)
    DestroyCam(specCam,false) specCam = nil break end
  local c = GetEntityCoords(t) local h = GetEntityHeading(t)
  local target = c + AryaRotateVector(off,h)
  local cur = GetCamCoord(specCam)
  SetCamCoord(specCam, cur.x+(target.x-cur.x)*0.1, cur.y+(target.y-cur.y)*0.1, cur.z+(target.z-cur.z)*0.1)
  PointCamAtEntity(specCam, t, 0.0,0.0,0.5, true)
  Wait(0) end end))LUA";
    inline const char* SpectateOff = R"LUA(
isSpectating = false
ClearFocus()
RenderScriptCams(false,true,0,false,false)
if specCam and DoesCamExist(specCam) then DestroyCam(specCam,false) specCam = nil end
)LUA";

    inline const char* CopyOutfit = R"LUA(
local pid = AryaSelectedPlayer()
if pid then
  SetPlayerModel(PlayerId(), GetEntityModel(GetPlayerPed(pid)))
  Wait(100)
  ClonePedToTarget(GetPlayerPed(pid), PlayerPedId())
else sendNotification("No player selected",2) end
)LUA";

    inline const char* TpToSelected = R"LUA(
local pid = AryaSelectedPlayer()
if pid then
  local p = GetPlayerPed(pid)
  if DoesEntityExist(p) then
    local c = GetEntityCoords(p)
    SetEntityCoords(PlayerPedId(), c.x,c.y,c.z, false,false,false,true) end
else sendNotification("No player selected",2) end
)LUA";

    inline const char* AttachVehicles = R"LUA(
Citizen.CreateThread(function()
  local pid = AryaSelectedPlayer()
  if not pid then sendNotification("No player selected",2) return end
  local ped = GetPlayerPed(pid)
  Citizen.CreateThread(function() for i=1,5 do
    Wait(20)
    for _,veh in ipairs(GetGamePool('CVehicle')) do
      if DoesEntityExist(veh) and GetEntityModel(veh) ~= GetHashKey("apc") then
        for j=1,3 do SetNetworkIdCanMigrate(NetworkGetNetworkIdFromEntity(veh),true) end
        for j=1,20 do NetworkRequestControlOfEntity(veh) end
        SetEntityAsMissionEntity(veh,false,true)
        for j=1,10 do NetworkRequestControlOfEntity(veh) end
        AttachEntityToEntity(veh, ped, GetPedBoneIndex(ped,31086), 0.0,0.0,0.0,
          math.random()*360.0, math.random()*360.0, math.random()*360.0, false,false,true,false,2,true)
        for j=1,6 do FreezeEntityPosition(veh,false) SetEntityAsMissionEntity(veh,true,false) end
        FreezeEntityPosition(veh,false)
      end
    end end end)
end))LUA";

    inline const char* RamPlayerOn = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
isRamming = true
Citizen.CreateThread(function()
  local t = GetPlayerPed(pid)
  while isRamming do
    for _,veh in ipairs(GetGamePool('CVehicle')) do
      if DoesEntityExist(veh) then
        DetachEntity(veh,true,false)
        for j=1,50 do
          NetworkRequestControlOfEntity(veh) DetachEntity(veh,true,false)
          SetNetworkIdCanMigrate(NetworkGetNetworkIdFromEntity(veh),true) end
        if DoesEntityExist(veh) and NetworkHasControlOfEntity(veh) then
          DetachEntity(veh,true,false) SetVehicleOnGroundProperly(veh)
          SetEntityAsMissionEntity(veh,true,false) SetVehicleDoorsLocked(veh,4)
          FreezeEntityPosition(veh,false)
          local c = GetEntityCoords(t) + (GetEntityForwardVector(t)*1.0)
          SetEntityCoordsNoOffset(veh,c.x,c.y,c.z,true,true,true)
          SetEntityHeading(veh,(GetEntityHeading(t)+180.0)%360.0)
          SetVehicleForwardSpeed(veh,500.0) end end
    end
    Wait(500)
  end end))LUA";
    inline const char* RamPlayerOff = "isRamming = false";

    inline const char* LaunchPlayer = R"LUA(
Citizen.CreateThread(function()
  local pid = AryaSelectedPlayer()
  if not pid then sendNotification("No player selected",2) return end
  local t = GetPlayerPed(pid) local c = GetEntityCoords(t)
  local hash = GetHashKey("mule5")
  MachoInjectResourceRaw("any", string.format([[
_G.CreateThread(function()
  local x,y,z = %.2f,%.2f,%.2f
  local h = %d
  _G.RequestModel(h) local to=0
  while not _G.HasModelLoaded(h) and to<100 do _G.Wait(10) to=to+1 end
  if _G.HasModelLoaded(h) then
    local v = _G.CreateVehicle(h,x,y,z+2.0,0.0,true,false)
    if _G.DoesEntityExist(v) then
      _G.SetEntityAsMissionEntity(v,true,true) _G.SetVehicleEngineOn(v,true,true,false)
      _G.SetVehicleOnGroundProperly(v) _G.SetEntityHasGravity(v,true)
      _G.SetEntityVisible(v,false,false) _G.SetEntityAlpha(v,0,false)
      _G.SetEntityCollision(v,true,true) _G.SetEntityDynamic(v,true) _G.ActivatePhysics(v)
      _G.FreezeEntityPosition(v,false)
      _G.SetEntityCoords(v,x,y,z+1.0,false,false,false,false)
      _G.Wait(2000)
      if _G.DoesEntityExist(v) then
        _G.ApplyForceToEntity(v,1,1000.0,0.0,500.0,0.0,0.0,0.0,0,true,true,true,false,true)
        _G.Wait(4000)
        if _G.DoesEntityExist(v) then _G.SetEntityAsMissionEntity(v,false,true) _G.DeleteEntity(v) end end
    end
    _G.SetModelAsNoLongerNeeded(h) end
end)]], c.x,c.y,c.z, hash))
end))LUA";

    inline const char* TazePlayer = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
if not hasTazer then
  sendNotification("Please Wait...",3) hasTazer = true
  giveWeapon('WEAPON_STUNGUN')
  local p = PlayerPedId()
  while not HasPedGotWeapon(p, GetHashKey("WEAPON_STUNGUN"), false) do Wait(250) p = PlayerPedId() end
  Wait(3500)
end
local nig = GetPlayerPed(pid)
local tp = GetEntityCoords(nig)
local own = GetEntityCoords(PlayerPedId())
local dmg = GetWeaponDamage(GetHashKey("WEAPON_STUNGUN"))
local w = 'WEAPON_STUNGUN'
local function shoot()
  for i=1,10 do
    local b = GetPedBoneIndex(nig,31086)
    local tc = vector3(table.unpack(GetWorldPositionOfEntityBone(nig,b)))
    ShootSingleBulletBetweenCoords(tc.x,tc.y,tc.z, tc.x,tc.y,tc.z-0.1, dmg,true,w,PlayerPedId(),true,false,100.0)
    Citizen.Wait(50) end
end
if #(own-tp) > 15.0 then
  SetEntityCoords(PlayerPedId(), tp.x,tp.y,tp.z-15.0, false,false,false,false)
  shoot()
  SetEntityCoords(PlayerPedId(), own.x,own.y,own.z, false,false,false,false)
else shoot() end
)LUA";

    inline const char* StealInventory = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
MachoInjectResource2(3, "any", [[TriggerServerEvent("inventory:server:OpenInventory","otherplayer",GetPlayerServerId(]]..pid..[[))]])
)LUA";

    inline const char* RobCash = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
MachoInjectResource2(3, "any", [[TriggerServerEvent("police:server:RobPlayer",GetPlayerServerId(]]..pid..[[))]])
)LUA";

    inline const char* ForceFall = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
MachoInjectResource2(3, "any", [[TriggerServerEvent('tackle:server:TacklePlayer',GetPlayerServerId(]]..pid..[[))]])
)LUA";

    inline const char* CrashPlayer = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
local ped = GetPlayerPed(pid)
if not IsPedInAnyVehicle(ped,false) then sendNotification("Player not in a vehicle",2) return end
local nv = GetVehiclePedIsUsing(ped,false)
if nv then
  TaskVehicleTempAction(ped,nv,15,3000) TaskVehicleTempAction(ped,nv,15,3000)
  for a=0,33 do TaskVehicleTempAction(ped,nv,a,5000) end
  for a=0,33 do TaskVehicleTempAction(ped,nv,a,5000) end
end
)LUA";

    inline const char* KillAllOn = R"LUA(
kill = true
CreateThread(function() while kill do Wait(100)
  local myPed = PlayerPedId() local w = GetSelectedPedWeapon(myPed)
  if w and w ~= 0 then
    local dmg = GetWeaponDamage(w)
    if dmg and dmg > 0 then
      for _,pid in ipairs(GetActivePlayers()) do
        if pid ~= PlayerId() then
          local p = GetPlayerPed(pid)
          if DoesEntityExist(p) and not IsEntityDead(p) then
            local b = GetPedBoneIndex(p,31086)
            local tc = vector3(table.unpack(GetWorldPositionOfEntityBone(p,b)))
            ShootSingleBulletBetweenCoords(tc.x,tc.y,tc.z, tc.x,tc.y,tc.z-0.1, dmg,true,w,myPed,true,false,100.0) end
        end end
    end end
end end))LUA";
    inline const char* KillAllOff = "kill = false";

    inline const char* TazeAllOn = R"LUA(
taze = true
if not hasTazer then
  sendNotification("Please Wait...",3) hasTazer = true
  giveWeapon('WEAPON_STUNGUN')
  local p = PlayerPedId()
  while not HasPedGotWeapon(p, GetHashKey("WEAPON_STUNGUN"), false) do Wait(250) p = PlayerPedId() end
  Wait(3500)
end
CreateThread(function() while taze do
  SetCurrentPedWeapon(PlayerPedId(), GetHashKey("WEAPON_STUNGUN"), true)
  Wait(100)
  local myPed = PlayerPedId() local w = GetHashKey("WEAPON_STUNGUN")
  local dmg = GetWeaponDamage(w)
  if dmg and dmg > 0 then
    for _,pid in ipairs(GetActivePlayers()) do
      if pid ~= PlayerId() then
        local p = GetPlayerPed(pid)
        if DoesEntityExist(p) and not IsEntityDead(p) then
          local b = GetPedBoneIndex(p,31086)
          local tc = vector3(table.unpack(GetWorldPositionOfEntityBone(p,b)))
          ShootSingleBulletBetweenCoords(tc.x,tc.y,tc.z, tc.x,tc.y,tc.z-0.1, dmg,true,w,myPed,true,false,100.0)
          Wait(5) end
      end end
  end
end end))LUA";
    inline const char* TazeAllOff = "taze = false";

    inline const char* VoiceOn = R"LUA(
voice = true
sendNotification("Voice Proximity Activated!",1)
Citizen.CreateThread(function() while voice do
  MumbleSetTalkerProximity(900000.0) NetworkSetVoiceActive(true)
  NetworkSetTalkerProximity(900000.0) NetworkSetVoiceActive(true)
  Citizen.Wait(1500) end end))LUA";
    inline const char* VoiceOff = R"LUA(
MumbleSetTalkerProximity(3.0) NetworkSetTalkerProximity(3.0)
sendNotification("Voice Proximity Deactivated!",3))LUA";

    inline const char* CrasherOn = R"LUA(
crasherActive = true
sendNotification("Crasher enabled",1)
CreateThread(function()
  local tracked, crashed = {}, {}
  while crasherActive do
    Wait(200)
    for _,pid in ipairs(GetActivePlayers()) do
      local p = GetPlayerPed(pid)
      if not crashed[pid] and IsPedInAnyVehicle(p,false) then tracked[pid] = GetPlayerName(pid) or "Unknown" end
    end
    for pid,name in pairs(tracked) do
      local p = GetPlayerPed(pid)
      if not DoesEntityExist(p) or not IsPedInAnyVehicle(p,false) then
        if not crashed[pid] then
          sendNotification(("Crasher - Player Gone -> %s"):format(name), 3)
          crashed[pid] = true end
        tracked[pid] = nil end
    end
  end end)
CreateThread(function() while crasherActive do
  Wait(0)
  for _,veh in ipairs(GetGamePool("CVehicle")) do
    local d = GetPedInVehicleSeat(veh,-1)
    if d ~= 0 and d ~= PlayerPedId() then
      SetNetworkIdCanMigrate(NetworkGetNetworkIdFromEntity(veh),true)
      TaskVehicleTempAction(d,veh,15,3000) TaskVehicleTempAction(d,veh,15,3000)
      for a=10,29 do TaskVehicleTempAction(d,veh,a,5000) end end
  end
  Wait(1500) end end))LUA";
    inline const char* CrasherOff = "crasherActive = false sendNotification(\"Crasher disabled\",3)";

    inline const char* DeleteAllVeh = "MachoInjectResource2(3,\"any\",[[for _,v in ipairs(GetGamePool('CVehicle')) do SetEntityAsMissionEntity(v,true,true) DeleteEntity(v) end]]) sendNotification(\"All vehicles deleted\",1)";
    inline const char* DeleteAllObj = "MachoInjectResource2(3,\"any\",[[for _,o in ipairs(GetGamePool('CObject')) do if DoesEntityExist(o) then DeleteEntity(o) end end]]) sendNotification(\"All objects deleted\",1)";
    inline const char* DeleteAllPeds = "MachoInjectResource2(3,\"any\",[[for _,o in ipairs(GetGamePool('CPed')) do if DoesEntityExist(o) then DeleteEntity(o) end end]]) sendNotification(\"All Peds deleted\",1)";

    inline const char* NoSafeZoneOn = R"LUA(
safe = true
sendNotification("No Safe-Zone Activated!",1)
CreateThread(function()
  MachoInjectResource2(3,'any',[[TriggerEvent("Melix:SpeedIgnore",true) TriggerEvent("Melix:SafeZoneIgnore",true)]])
  while safe do Wait(0)
    SetVehicleMaxSpeed(GetVehiclePedIsIn(PlayerPedId(),false), 9999999999)
    SetCanAttackFriendly(PlayerPedId(),true,true) NetworkSetFriendlyFireOption(true)
    DisablePlayerFiring(PlayerPedId(),false)
    EnableAllControlActions(0) EnableAllControlActions(1)
    Wait(1) end end))LUA";
    inline const char* NoSafeZoneOff = "safe = false sendNotification(\"No Safe-Zone Deactivated!\",3)";

    inline const char* SoloOn = "sendNotification(\"Solo Session Activated!\",1) NetworkStartSoloTutorialSession()";
    inline const char* SoloOff = "NetworkEndTutorialSession() sendNotification(\"Solo Session disabled\",3)";

    inline const char* MoneyExploitOn = R"LUA(
MachoInjectResource2(3,'vrp',[[
local keepRunning = true
tvRP.CheckPayChecck = function() return true end
Citizen.CreateThread(function() while keepRunning do Wait(0)
  Tunnel.getInterface("vRP","vRP").Paycheck({}) Wait(10) end end)
PayCheckExploitThread = { stop = function() keepRunning = false end }]])
sendNotification("Money Exploit Activated!",1))LUA";
    inline const char* MoneyExploitOff = R"LUA(
MachoInjectResource2(3,'vrp',[[if PayCheckExploitThread then PayCheckExploitThread.stop() PayCheckExploitThread = nil end]])
sendNotification("Money Exploit Deactivated!",2))LUA";

    inline const char* BlockerOn = R"LUA(
blockVRP = true
sendNotification("Blocker Activated!",1)
MachoInjectResource2(3,'Melix_Files',[[
drag = false
original_AttachEntityToEntity = original_AttachEntityToEntity or AttachEntityToEntity
AttachEntityToEntity = function() return 0 end]])
MachoInjectResource2(3,'Danger_Files',[[
original_AttachEntityToEntity = original_AttachEntityToEntity or AttachEntityToEntity
AttachEntityToEntity = function() return 0 end
original_TaskPlayAnim = original_TaskPlayAnim or TaskPlayAnim
TaskPlayAnim = function() return 0 end]])
MachoInjectResource2(3,'vrp',[[
original_tvRP = original_tvRP or {}
original_tvRP.teleport = original_tvRP.teleport or tvRP.teleport
original_tvRP.toggleHandcuff = original_tvRP.toggleHandcuff or tvRP.toggleHandcuff
original_tvRP.jail = original_tvRP.jail or tvRP.jail
original_tvRP.freeze = original_tvRP.freeze or tvRP.freeze
tvRP.teleport = function() return true end
tvRP.toggleHandcuff = function() return true end
tvRP.jail = function() return true end
tvRP.freeze = function() return true end]])
)LUA";
    inline const char* BlockerOff = R"LUA(
blockVRP = false
sendNotification("Blocker Deactivated!",2)
MachoInjectResource2(3,'Melix_Files',[[
if original_AttachEntityToEntity then AttachEntityToEntity = original_AttachEntityToEntity original_AttachEntityToEntity = nil end]])
MachoInjectResource2(3,'Danger_Files',[[
if original_AttachEntityToEntity then AttachEntityToEntity = original_AttachEntityToEntity original_AttachEntityToEntity = nil end
if original_TaskPlayAnim then TaskPlayAnim = original_TaskPlayAnim original_TaskPlayAnim = nil end]])
MachoInjectResource2(3,'vrp',[[
if original_tvRP then
  if original_tvRP.teleport then tvRP.teleport = original_tvRP.teleport end
  if original_tvRP.toggleHandcuff then tvRP.toggleHandcuff = original_tvRP.toggleHandcuff end
  if original_tvRP.jail then tvRP.jail = original_tvRP.jail end
  if original_tvRP.freeze then tvRP.freeze = original_tvRP.freeze end
  original_tvRP = nil end]])
)LUA";

    inline const char* UnJail = R"LUA(
local out = vector3(155.948,-1000.25,29.357)
if resourceExists and resourceExists("Danger_Jail") then
  MachoResourceStop("Danger_Jail")
  SetEntityCoords(PlayerPedId(), out.x,out.y,out.z, false,false,false,true) end
sendNotification("You Are Free!",1)
)LUA";

    inline const char* UnCuff = R"LUA(
sendNotification("UnCuffed & UnDragged!",1)
MachoInjectResource2(3,'Melix_Files',[[drag = false]])
MachoInjectResource2(3,'vrp',[[tvRP.toggleHandcuff()]])
)LUA";

    inline const char* Blips = "MachoInjectResource2(3,'Melix_Files',[[TriggerEvent(\"showBlips\")]])";

    // ------- Weapons -------
    inline const char* RemoveAllWeapons = "RemoveAllPedWeapons(PlayerPedId(), true) sendNotification(\"All weapons removed\",2)";

    inline const char* LoadoutSafe = R"LUA(
local a = {'WEAPON_APPISTOL','WEAPON_PISTOL','WEAPON_PUMPSHOTGUN','WEAPON_MICROSMG','WEAPON_SMG','WEAPON_ASSAULTRIFLE'}
for i=1,#a do GiveWeaponToPed(PlayerPedId(), GetHashKey(a[i]), 250, false, false) end
sendNotification("All weapons given",1)
)LUA";

    inline const char* MaxOutWeapon = R"LUA(
local w = GetSelectedPedWeapon(PlayerPedId())
if w == 0 then return end
local function give(l) for _,c in ipairs(l) do GiveWeaponComponentToPed(PlayerPedId(), w, c) end end
give({0x65EA7EBB,0x837445AA,0xA73D4664,0xC304849A,0xE608B35E})
give({0xED265A1C,0xD67B4F2D,0x249A17D5,0xD9D3AC92,0x7B0033B3,0x64F9C62B,0xCE8C0772,0x5ED6C128,0x33BA12E8,0x81786CA9,0x10E6BA2B,0x350966FB,0xBB46E417,0x937ED0B7,0xB9835B2E,0xB92C6979,0x334A5203,0x86BD7F72,0x971CF6FD,0xB1214F9B,0x91109691,0x8EC1C979,0x7C8BD10E,0xB3688B0F,0xEFB00628,0xDE1FA12C,0xD12ACA6F,0x5DD5DBD5,0x59FF9BF8,0x684ACE42,0x82158B47,0xD6C59CD6,0x17DF42E9,0xEAC8C270,0xE6CFD1AA,0x2CD8FF9D,0xCCFD2AC5})
give({0x359B7AAE,0x7BC4CDDC})
give({0x9D2FBF29,0xA0D89C42,0xAA2C45B4,0xD2443DDC,0x3CC6BA57,0x3C00AFED})
sendNotification("Weapon maxed out",1)
)LUA";

    inline const char* AddSuppressor = R"LUA(
local w = GetSelectedPedWeapon(PlayerPedId()) if w == 0 then return end
for _,c in ipairs({0x65EA7EBB,0x837445AA,0xA73D4664,0xC304849A,0xE608B35E}) do GiveWeaponComponentToPed(PlayerPedId(),w,c) end
sendNotification("Suppressor added",1)
)LUA";

    inline const char* AddExtendedClip = R"LUA(
local w = GetSelectedPedWeapon(PlayerPedId()) if w == 0 then return end
for _,c in ipairs({0xED265A1C,0xD67B4F2D,0x249A17D5,0xD9D3AC92,0x7B0033B3,0x64F9C62B,0xCE8C0772,0x5ED6C128,0x33BA12E8,0x81786CA9,0x10E6BA2B,0x350966FB,0xBB46E417,0x937ED0B7,0xB9835B2E,0xB92C6979,0x334A5203,0x86BD7F72,0x971CF6FD,0xB1214F9B,0x91109691,0x8EC1C979,0x7C8BD10E,0xB3688B0F,0xEFB00628,0xDE1FA12C,0xD12ACA6F,0x5DD5DBD5,0x59FF9BF8,0x684ACE42,0x82158B47,0xD6C59CD6,0x17DF42E9,0xEAC8C270,0xE6CFD1AA,0x2CD8FF9D,0xCCFD2AC5}) do GiveWeaponComponentToPed(PlayerPedId(),w,c) end
)LUA";

    inline const char* AddFlashlight = R"LUA(
local w = GetSelectedPedWeapon(PlayerPedId()) if w == 0 then return end
for _,c in ipairs({0x359B7AAE,0x7BC4CDDC}) do GiveWeaponComponentToPed(PlayerPedId(),w,c) end
)LUA";

    inline const char* AddScope = R"LUA(
local w = GetSelectedPedWeapon(PlayerPedId()) if w == 0 then return end
for _,c in ipairs({0x9D2FBF29,0xA0D89C42,0xAA2C45B4,0xD2443DDC,0x3CC6BA57,0x3C00AFED}) do GiveWeaponComponentToPed(PlayerPedId(),w,c) end
)LUA";

    inline const char* InfiniteAmmoOn = R"LUA(
infiniteAmmo = true sendNotification("Infinite Ammo enabled",1)
CreateThread(function() while infiniteAmmo do Wait(500)
  local w = GetSelectedPedWeapon(PlayerPedId())
  if w ~= GetHashKey("WEAPON_UNARMED") then
    if GetAmmoInPedWeapon(PlayerPedId(),w) < 25 then AddAmmoToPed(PlayerPedId(),w,100) end end
end end))LUA";
    inline const char* InfiniteAmmoOff = "infiniteAmmo = false sendNotification(\"Infinite Ammo disabled\",2)";

    inline const char* InfiniteClipOn = "clip = true SetPedInfiniteAmmoClip(PlayerPedId(),true) sendNotification(\"Infinite Clip enabled\",1)";
    inline const char* InfiniteClipOff = "clip = false SetPedInfiniteAmmoClip(PlayerPedId(),false) sendNotification(\"Infinite Clip disabled\",3)";

    inline const char* RapidFireOn = R"LUA(
rapidFire = true sendNotification("Rapid Fire enabled",1)
CreateThread(function() while rapidFire do Wait(0)
  local ped = PlayerPedId() local w = GetSelectedPedWeapon(ped)
  if w ~= GetHashKey("WEAPON_UNARMED") then
    local dmg = GetWeaponDamage(w)
    DisablePlayerFiring(ped,true)
    if IsDisabledControlPressed(0,24) then
      local cf = GetGameplayCamCoord() local cr = GetGameplayCamRot(2)
      local d = vector3(-math.sin(math.rad(cr.z))*math.cos(math.rad(cr.x)), math.cos(math.rad(cr.z))*math.cos(math.rad(cr.x)), math.sin(math.rad(cr.x)))
      local t = cf + d*400.0
      ShootSingleBulletBetweenCoords(cf.x,cf.y,cf.z, t.x,t.y,t.z, dmg,true,w,ped,true,false,-1.0) end
  end
end end))LUA";
    inline const char* RapidFireOff = "rapidFire = false sendNotification(\"Rapid Fire disabled\",2)";

    inline const char* NoRecoilOn = R"LUA(
noRecoilShake = true sendNotification("No Recoil Shake enabled",1)
CreateThread(function() while noRecoilShake do Wait(0)
  local w = GetSelectedPedWeapon(PlayerPedId())
  if w ~= GetHashKey("WEAPON_UNARMED") then SetWeaponRecoilShakeAmplitude(w,0.0) end
end end))LUA";
    inline const char* NoRecoilOff = "noRecoilShake = false sendNotification(\"No Recoil Shake disabled\",2)";

    inline const char* NoSpreadOn = R"LUA(
noSpread = true sendNotification("No Spread enabled",1)
CreateThread(function() while noSpread do Wait(0)
  local w = GetSelectedPedWeapon(PlayerPedId())
  if w ~= GetHashKey("WEAPON_UNARMED") then SetWeaponAccuracySpread(w,0.0) end
end end))LUA";
    inline const char* NoSpreadOff = "noSpread = false sendNotification(\"No Spread disabled\",2)";

    inline const char* OneShotOn = R"LUA(
oneShotKill = true sendNotification("One Shot Kill enabled",1)
CreateThread(function() while oneShotKill do Wait(0)
  local ped = PlayerPedId()
  if GetSelectedPedWeapon(ped) ~= GetHashKey("WEAPON_UNARMED") then SetPlayerWeaponDamageModifier(ped,999.0) end
end end))LUA";
    inline const char* OneShotOff = "oneShotKill = false sendNotification(\"One Shot Kill disabled\",2)";

    // ------- Vehicle -------
    inline const char* RepairVehicle = R"LUA(
if IsPedInAnyVehicle(PlayerPedId(),false) then
  local v = GetVehiclePedIsUsing(PlayerPedId(),false)
  if v and v ~= 0 then SetVehicleFixed(v) SetVehicleDeformationFixed(v) SetVehicleUndriveable(v,false) SetVehicleEngineOn(v,true,true,false) end
else sendNotification("Not in a vehicle",2) end
)LUA";

    inline const char* CleanVehicle = R"LUA(
if IsPedInAnyVehicle(PlayerPedId(),false) then
  local v = GetVehiclePedIsUsing(PlayerPedId(),false)
  if v and v ~= 0 then SetVehicleDirtLevel(v,0.0) WashDecalsFromVehicle(v,1.0) sendNotification("Vehicle cleaned",1) end
else sendNotification("Not in a vehicle",2) end
)LUA";

    inline const char* AutoFixOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
autoFixVehicleEnabled = true sendNotification("Auto Fix Vehicle enabled",1)
CreateThread(function() while autoFixVehicleEnabled do Wait(1000)
  if IsPedInAnyVehicle(PlayerPedId(),false) then
    local v = GetVehiclePedIsUsing(PlayerPedId(),false)
    if v and v ~= 0 then SetVehicleFixed(v) SetVehicleDeformationFixed(v) SetVehicleUndriveable(v,false) SetVehicleEngineOn(v,true,true,false) end
  else break end
end end))LUA";
    inline const char* AutoFixOff = "autoFixVehicleEnabled = false sendNotification(\"Auto Fix Vehicle disabled\",3)";

    inline const char* VehGodOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
vehicleGodmodeEnabled = true
local v = GetVehiclePedIsUsing(PlayerPedId(),false)
if v and v ~= 0 then SetEntityInvincible(v,true) SetVehicleCanBeVisiblyDamaged(v,false) end
sendNotification("Vehicle GodMode enabled",1)
CreateThread(function() while vehicleGodmodeEnabled do Wait(100)
  if IsPedInAnyVehicle(PlayerPedId(),false) then
    local c = GetVehiclePedIsUsing(PlayerPedId(),false)
    if c and c ~= 0 then SetEntityInvincible(c,true) SetVehicleCanBeVisiblyDamaged(c,false) end end
end end))LUA";
    inline const char* VehGodOff = R"LUA(
vehicleGodmodeEnabled = false
local v = GetVehiclePedIsUsing(PlayerPedId(),false)
if v and v ~= 0 then SetEntityInvincible(v,false) SetVehicleCanBeVisiblyDamaged(v,true) end
sendNotification("Vehicle GodMode disabled",3))LUA";

    inline const char* FuelOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
unlimitedFuelEnabled = true sendNotification("Unlimited Fuel enabled",1)
CreateThread(function() while unlimitedFuelEnabled do Wait(100)
  if IsPedInAnyVehicle(PlayerPedId(),false) then
    local v = GetVehiclePedIsUsing(PlayerPedId(),false)
    if v and v ~= 0 then SetVehicleFuelLevel(v,100.0) end
  else break end
end end))LUA";
    inline const char* FuelOff = "unlimitedFuelEnabled = false sendNotification(\"Unlimited Fuel disabled\",3)";

    inline const char* VehInvisibleOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
sendNotification("Vehicle Invisibilty Activated!",1)
SetEntityVisible(GetVehiclePedIsUsing(PlayerPedId(),false), false))LUA";
    inline const char* VehInvisibleOff = R"LUA(
SetEntityVisible(GetVehiclePedIsUsing(PlayerPedId(),false), true)
sendNotification("Vehicle Invisibility disabled",3))LUA";

    inline const char* FlipVehicle = R"LUA(
if IsPedInAnyVehicle(PlayerPedId(),false) then
  local v = GetVehiclePedIsUsing(PlayerPedId(),false)
  if v and v ~= 0 then
    local h = GetEntityHeading(v) local p = GetEntityCoords(v)
    SetEntityCoords(v,p.x,p.y,p.z+1.0,false,false,false,true)
    SetEntityRotation(v,0.0,0.0,h,2,true) SetVehicleOnGroundProperly(v) end
else sendNotification("Not in a vehicle",2) end
)LUA";

    inline const char* NoFallOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
falla = true sendNotification("No Fall Activated!",1)
Citizen.CreateThread(function() while falla do Citizen.Wait(0)
  SetPedCanBeKnockedOffVehicle(PlayerPedId(),false) SetPedStayInVehicleWhenJacked(PlayerPedId(),true) end end))LUA";
    inline const char* NoFallOff = R"LUA(
falla = false sendNotification("No Fall Deactivated!",3)
SetPedCanBeKnockedOffVehicle(PlayerPedId(),true) SetPedStayInVehicleWhenJacked(PlayerPedId(),false))LUA";

    inline const char* InstantBrakesOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
antifreeze = true sendNotification("Instant Brakes enabled",1)
CreateThread(function() while antifreeze do Wait(0)
  if IsPedInAnyVehicle(PlayerPedId(),false) and (IsControlJustPressed(0,8) or IsControlJustPressed(0,22)) then
    local v = GetVehiclePedIsUsing(PlayerPedId(),false)
    if v and v ~= 0 then local c = GetEntityCoords(v) SetEntityCoordsNoOffset(v,c.x,c.y,c.z,true,true,true) end end
end end))LUA";
    inline const char* InstantBrakesOff = "antifreeze = false sendNotification(\"Instant Brakes disabled\",3)";

    inline const char* BunnyhopOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
bunnyHop = true sendNotification("Bunnyhop enabled",1)
CreateThread(function() while bunnyHop do Wait(0)
  if IsPedInAnyVehicle(PlayerPedId(),false) and IsControlJustPressed(0,22) then
    local v = GetVehiclePedIsUsing(PlayerPedId(),false)
    ApplyForceToEntity(v,3,0.0,0.0,8.0,0.0,0.0,0.0,0,0,0,1,1,1) end
end end))LUA";
    inline const char* BunnyhopOff = "bunnyHop = false sendNotification(\"Bunnyhop disabled\",3)";

    inline const char* TuningUpgrade = R"LUA(
if IsPedInAnyVehicle(PlayerPedId(),false) then
  local v = GetVehiclePedIsUsing(PlayerPedId(),false)
  if v and v ~= 0 then
    SetVehicleFixed(v) SetVehicleDeformationFixed(v) SetVehicleUndriveable(v,false) SetVehicleEngineOn(v,true,true,false)
    SetVehicleModKit(v,0)
    SetVehicleMod(v,11,GetNumVehicleMods(v,11)-1,false)
    SetVehicleMod(v,12,GetNumVehicleMods(v,12)-1,false)
    SetVehicleMod(v,13,GetNumVehicleMods(v,13)-1,false)
    SetVehicleMod(v,15,GetNumVehicleMods(v,15)-2,false)
    SetVehicleMod(v,16,GetNumVehicleMods(v,16)-1,false)
    ToggleVehicleMod(v,17,true) ToggleVehicleMod(v,18,true)
    ToggleVehicleMod(v,19,true) ToggleVehicleMod(v,21,true) end
else sendNotification("Not in a vehicle",2) end
)LUA";

    inline const char* BodyUpgrade = R"LUA(
if IsPedInAnyVehicle(PlayerPedId(),false) then
  local v = GetVehiclePedIsUsing(PlayerPedId(),false)
  if v and v ~= 0 then
    SetVehicleFixed(v) SetVehicleDeformationFixed(v) SetVehicleUndriveable(v,false) SetVehicleEngineOn(v,true,true,false)
    SetVehicleModKit(v,0)
    SetVehicleCustomPrimaryColour(v,0,0,0) SetVehicleCustomSecondaryColour(v,255,255,255)
    SetVehicleColours(v,54,54) SetVehicleExtraColours(v,3,false)
    ToggleVehicleMod(v,18,true) ToggleVehicleMod(v,22,true)
    SetVehicleMod(v,16,5,false) SetVehicleMod(v,12,2,false) SetVehicleMod(v,11,3,false)
    SetVehicleMod(v,14,14,false) SetVehicleMod(v,15,3,false) SetVehicleMod(v,13,2,false)
    SetVehicleWindowTint(v,5) SetVehicleWheelType(v,7) SetVehicleMod(v,23,21,true)
    for i=0,10 do SetVehicleMod(v,i,1,false) end
    for i=0,3 do SetVehicleNeonLightEnabled(v,i,true) end
    SetVehicleNeonLightsColour(v,255,255,255)
    ToggleVehicleMod(v,20,true) SetVehicleTyreSmokeColor(v,255,255,255)
    SetVehicleMod(v,11,GetNumVehicleMods(v,11)-1,false)
    SetVehicleMod(v,12,GetNumVehicleMods(v,12)-1,false)
    SetVehicleMod(v,13,GetNumVehicleMods(v,13)-1,false)
    SetVehicleMod(v,15,GetNumVehicleMods(v,15)-2,false)
    SetVehicleMod(v,16,GetNumVehicleMods(v,16)-1,false)
    ToggleVehicleMod(v,17,true) ToggleVehicleMod(v,18,true)
    ToggleVehicleMod(v,19,true) ToggleVehicleMod(v,21,true) end
else sendNotification("Not in a vehicle",2) end
)LUA";

    inline const char* PowerMultOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
powerEnabled = true sendNotification("Power Multiplier Activated!",1)
CreateThread(function() while powerEnabled do Wait(0)
  if IsPedInAnyVehicle(PlayerPedId(),false) then
    local v = GetVehiclePedIsUsing(PlayerPedId(),false)
    if v and v ~= 0 then SetVehicleEnginePowerMultiplier(v, powerValue) end end
end end))LUA";
    inline const char* PowerMultOff = "powerEnabled = false sendNotification(\"Power Multiplier Deactivated!\",3)";

    inline const char* TorqueMultOn = R"LUA(
if not IsPedInAnyVehicle(PlayerPedId(),false) then sendNotification("Not in a vehicle",2) return end
torqueEnabled = true sendNotification("Torque Multiplier Activated!",1)
CreateThread(function() while torqueEnabled do Wait(0)
  if IsPedInAnyVehicle(PlayerPedId(),false) then
    local v = GetVehiclePedIsUsing(PlayerPedId(),false)
    if v and v ~= 0 then SetVehicleEngineTorqueMultiplier(v, torqueValue) end end
end end))LUA";
    inline const char* TorqueMultOff = "torqueEnabled = false sendNotification(\"Torque Multiplier Deactivated!\",3)";

    inline const char* EnterNearest = R"LUA(
local ped = PlayerPedId() local pos = GetEntityCoords(ped)
local best, min = nil, 999999.0
for _,v in ipairs(GetGamePool("CVehicle")) do
  if GetPedInVehicleSeat(v,-1) == 0 then
    local d = #(pos - GetEntityCoords(v))
    if d < min then min = d best = v end end end
if best then NetworkRequestControlOfEntity(best) TaskWarpPedIntoVehicle(ped,best,-1)
else sendNotification("No vehicles found",2) end
)LUA";

    inline const char* DeleteVehicle = R"LUA(
if IsPedInAnyVehicle(PlayerPedId(),false) then
  MachoInjectResource2(3,'any',[[
    local v = GetVehiclePedIsIn(PlayerPedId(),false)
    if v and v ~= 0 then SetEntityAsMissionEntity(v,true,true) DeleteVehicle(v) end]])
else sendNotification("Not in a vehicle",2) end
)LUA";

    inline const char* NpcHijack = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
if isSpectating then NetworkSetInSpectatorMode(false, PlayerPedId()) Wait(100) end
local ped = GetPlayerPed(pid)
if not IsPedInAnyVehicle(ped,false) then sendNotification("Player is not in a vehicle",2) return end
local my = GetEntityCoords(PlayerPedId())
local veh = GetVehiclePedIsUsing(ped)
MachoInjectResourceRaw("any", AryaHijackCode(veh, my.x, my.y, my.z))
if isSpectating then
  local t0 = GetGameTimer()
  while IsPedInAnyVehicle(ped,false) do if GetGameTimer()-t0 >= 5000 then break end Wait(10) end
  if not IsPedInAnyVehicle(ped,false) then NetworkSetInSpectatorMode(true, ped) end end
)LUA";

    inline const char* ExplodeVehicle = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
if isSpectating then NetworkSetInSpectatorMode(false, PlayerPedId()) Wait(100) end
local ped = GetPlayerPed(pid)
if not IsPedInAnyVehicle(ped,false) then sendNotification("Player is not in a vehicle",2) return end
local my = GetEntityCoords(PlayerPedId())
local veh = GetVehiclePedIsUsing(ped)
SetPedConfigFlag(PlayerPedId(),342,false) SetPedConfigFlag(PlayerPedId(),252,true)
SetPedConfigFlag(PlayerPedId(),141,true) SetPedConfigFlag(PlayerPedId(),144,true)
MachoInjectResourceRaw("any", AryaExplodeVehicleCode(veh, my.x, my.y, my.z))
if isSpectating then
  local t0 = GetGameTimer()
  while IsPedInAnyVehicle(ped,false) do if GetGameTimer()-t0 >= 5000 then break end Wait(10) end
  if not IsPedInAnyVehicle(ped,false) then NetworkSetInSpectatorMode(true, ped) end end
)LUA";

    inline const char* DeletePlayerVehicle = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
if isSpectating then NetworkSetInSpectatorMode(false, PlayerPedId()) Wait(100) end
local ped = GetPlayerPed(pid)
if not IsPedInAnyVehicle(ped,false) then sendNotification("Player is not in a vehicle",2) return end
local my = GetEntityCoords(PlayerPedId())
local veh = GetVehiclePedIsUsing(ped)
SetPedConfigFlag(PlayerPedId(),342,false) SetPedConfigFlag(PlayerPedId(),252,true)
SetPedConfigFlag(PlayerPedId(),141,true) SetPedConfigFlag(PlayerPedId(),144,true)
MachoInjectResourceRaw("any", AryaDeleteVehicleCode(veh, my.x, my.y, my.z))
if isSpectating then
  local t0 = GetGameTimer()
  while IsPedInAnyVehicle(ped,false) do if GetGameTimer()-t0 >= 5000 then break end Wait(10) end
  if not IsPedInAnyVehicle(ped,false) then NetworkSetInSpectatorMode(true, ped) end end
)LUA";

    inline const char* LaunchVehicle = R"LUA(
local ped = PlayerPedId() local orig = GetEntityCoords(ped)
local wasSpec = isSpectating
if wasSpec then NetworkSetInSpectatorMode(false, ped) Wait(250) end
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
local tp = GetPlayerPed(pid) local tv = GetVehiclePedIsUsing(tp,false)
if not tv or tv == 0 then sendNotification("Player not in a vehicle",2) return end
local myV = nil
if IsPedInAnyVehicle(ped,false) then myV = GetVehiclePedIsUsing(ped,false)
else
  local pc = GetEntityCoords(ped)
  for _,v in ipairs(GetGamePool("CVehicle")) do
    if DoesEntityExist(v) and GetPedInVehicleSeat(v,-1) == 0 and GetEntityAttachedTo(v) == 0 then
      if #(pc - GetEntityCoords(v)) < 5000.0 then
        NetworkRequestControlOfEntity(v) SetEntityAsMissionEntity(v,true,true)
        for j=1,3 do SetNetworkIdCanMigrate(NetworkGetNetworkIdFromEntity(v),true) end
        for j=1,20 do NetworkRequestControlOfEntity(v) end
        SetEntityAsMissionEntity(v,false,true)
        for j=1,10 do NetworkRequestControlOfEntity(v) end
        SetPedIntoVehicle(ped,v,-1) myV = v break end end end end
if not myV then sendNotification("No vehicles found nearby",2) return end
Wait(1500)
DetachEntity(myV,true,false) NetworkRequestControlOfEntity(myV) SetEntityAsMissionEntity(myV,true,true)
ClearPedTasksImmediately(ped)
SetEntityCoordsNoOffset(ped, orig.x,orig.y,orig.z, false,false,false,true)
SetEntityVisible(myV,false)
AttachEntityToEntity(myV, tp, GetPedBoneIndex(tp,57005), 0,0,-1.0, 0,0,0, false,true,true,true,1,true)
Wait(250)
if wasSpec then NetworkSetInSpectatorMode(true, tp) end
)LUA";

    inline const char* TeleportPassenger = R"LUA(
local pid = AryaSelectedPlayer()
if not pid then sendNotification("No player selected",2) return end
local ped = GetPlayerPed(pid)
if not IsPedInAnyVehicle(ped,false) then sendNotification("Player not in a vehicle",2) return end
local v = GetVehiclePedIsUsing(ped,false)
if v and v ~= 0 then
  SetVehicleDoorsLocked(v,1) SetVehicleDoorsLockedForAllPlayers(v,false)
  for seat = -1, GetVehicleMaxNumberOfPassengers(v)-1 do
    if IsVehicleSeatFree(v,seat) then SetPedIntoVehicle(PlayerPedId(),v,seat) break end end end
)LUA";

    // ------- Misc / Freecam / Bypass -------
    inline const char* DetectAC = R"LUA(
local found = nil
if resourceExists then
  for _,n in ipairs({"WaveShield","ElectronAC","ReaperV4"}) do
    if resourceExists(n) then found = n break end end
  if not found then
    local files = {{"shared1.js","Eagle-AntiCheat"},{"shared_fg-obfuscated.lua","FiveGuard"},
      {"waveshield.js","WaveShield"},{"src/fire-client.lua","FireAC"},
      {"stream/mads_no_exp_pumps.ytyp","ElectronAC"},
      {"client/client-obfuscated.lua","CyberAnticheat"},{"secureserve.key","SecureServe"}}
    for i=0,GetNumResources()-1 do
      local r = GetResourceByFindIndex(i)
      for _,f in ipairs(files) do
        if LoadResourceFile(r, f[1]) then found = f[2] break end end
      if found then break end end end end
if found then sendNotification(found.." | "..found,1) else sendNotification("No anticheat detected!",3) end
)LUA";

    inline const char* FiveGuardBypass = R"LUA(
sendNotification("Bypassing FiveGuard",1)
CreateThread(function() while true do Wait(0) if resourceExists and resourceExists("FiveGuard") then MachoResourceStop("FiveGuard") end end end))LUA";

    inline const char* EagleBypass = R"LUA(
sendNotification("Bypassing Eagle-AntiCheat",1)
local blocked = {"Eagle-Panel:Server:ProcessServerCallback","Core:Server:ProcessServerCallback",
 "EagleCore:Server:TriggerCallback","screenshot","EagleCore:Client:TriggerCallback",
 "RegisterClientCallbackNew","Eagle:clrarp","Eagle:clrarprops","Eagle:clrarc","eagle:allkekw",
 "vRP:tunnnel_req:cf","CEventGunShot"}
AryaEagleBypass()
)LUA";

    inline const char* MiamiBypass = R"LUA(
sendNotification("Bypassing Miami!",1)
local br = "for name,func in pairs(_G) do _G[name] = nil end"
MachoInjectResource2(3,"xzFastCheck",br)
MachoInjectResource2(3,"FastCheck2",br)
CreateThread(function() while true do Wait(0) MachoResourceStop("FastCheck2") MachoResourceStop("xzFastCheck") end end))LUA";

    inline const char* ElectronBypass = R"LUA(
sendNotification("Bypassing Electron!",1)
CreateThread(function() Wait(5000) AryaElectronBypass() end))LUA";

    inline const char* FreecamOn = R"LUA(
HookFree = true
_G.freeCamActive = true
AryaFreecamStart()
sendNotification("FreeCam activated",1))LUA";
    inline const char* FreecamOff = R"LUA(
AryaFreecamStop()
sendNotification("FreeCam deactivated",3))LUA";

}