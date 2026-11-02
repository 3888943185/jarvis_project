-- ESP8266 TCP 双向转发
local WIFI_SSID = "你的手机热点名字"
local WIFI_PASS = "你的热点密码"
local TARGET_IP = "手机 Termux 的局域网 IP"
local TARGET_PORT = 8080

wifi.setmode(wifi.STATION)
wifi.sta.config(WIFI_SSID, WIFI_PASS)
wifi.sta.autoconnect(1)

print("正在连 WiFi…")
wifi.sta.connect()

tmr.alarm(1, 1000, 1, function()
    if wifi.sta.getip() == nil then
        print("等待 IP")
    else
        tmr.stop(1)
        print("连上了，ESP IP：" .. wifi.sta.getip())

        local client = net.createConnection(net.TCP, 0)
        client:connect(TARGET_PORT, TARGET_IP)

        client:on("receive", function(sck, data)
            print("收到，转发：" .. data)
            -- 如果以后要往串口发就在这里加
        end)

        client:on("disconnection", function(sck)
            print("连接断开，稍后重连")
            node.restart()
        end)
    end
end)

