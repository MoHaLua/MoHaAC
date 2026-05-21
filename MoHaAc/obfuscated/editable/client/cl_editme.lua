function ClientLoadESX()
    return exports["es_extended"]:getSharedObject()
end

function IsCarried(ped)
    local anims = {
        {
            dict = "nm", -- Carry
            name = "firemans_carry"
        },
        {
            dict = "anim@arena@celeb@flat@paired@no_props@", -- Piggyback
            name = "piggyback_c_player_b"
        },
    }

    for _, data in pairs(anims) do
        if IsEntityPlayingAnim(ped, data.dict, data.name, 3) then
            return true
        end
    end
    
    return false
end
