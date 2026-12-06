#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/pax/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/pax/sdk/FileManagement.h"
#include "hps/hps_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/pax/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/pax/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "pal/pax/sdk/Wifi.h"

/* ==========================================================================
 * 1. Low-Level PAX Wi-Fi Module Wrappers
 * ========================================================================== */

int wifi_openWifiModule(void) {
    return WifiOpen();
}

int wifi_closeWifiModule(void) {
    return WifiClose();
}

int wifi_scan(WifiInformation *outputWifiInformation, int numberOfWifiInformation) {
    return WifiScan(outputWifiInformation, numberOfWifiInformation);
}

int wifi_connectToWifiInformation(WifiInformation *wifiInformation, WifiParameter *wifiParameter) {
    return WifiConnect(wifiInformation, wifiParameter);
}

int wifi_getCurrentStatusOfWifiInformation(WifiInformation *outputWifiInformation) {
    return WifiCheck(outputWifiInformation);
}

int wifi_disConnectFromCurrentWifiInformation(void) {
    return WifiDisconnect();
}

int wifi_copyIPAddressFormatForWifi(unsigned char *destinationIpAddress, unsigned char *sourceIpAddress) {
    int i;
    int j = 0;
    int count = 0;
    unsigned char tmp[4];

    if (!destinationIpAddress || !sourceIpAddress) {
        return FAIL;
    }

    memset(tmp, 0, sizeof(tmp));
    for (i = 0; i < 16; ++i) {
        if (sourceIpAddress[i] != '.' && sourceIpAddress[i] != '\0') {
            if (j < 3) {
                tmp[j++] = sourceIpAddress[i];
            }
        } else {
            if (count < 4) {
                destinationIpAddress[count++] = (unsigned char)atoi((char *)tmp);
            }
            memset(tmp, 0, sizeof(tmp));
            j = 0;
            if (sourceIpAddress[i] == '\0') {
                break;
            }
        }
    }
    return SUCCESSFULL;
}

int wifi_isConnectedWifiInformation(void) {
    WifiInformation ap;
    memset(&ap, 0, sizeof(ap));
    return (wifi_getCurrentStatusOfWifiInformation(&ap) > 0) ? SUCCESSFULL : FAIL;
}

/* ==========================================================================
 * 2. Persistent Wi-Fi Configuration Getters / Setters
 * ========================================================================== */

int wifi_setWifiConnectionConfig(WifiConnectionConfig *cfg) {
    int fRet;
    if (!cfg) return FAIL;
    fRet = NetDevGet(WIFI_ROUTE_NUM,
                     terminalConfig.netSetting.wifi.localIP,
                     terminalConfig.netSetting.wifi.subnetMask,
                     terminalConfig.netSetting.wifi.gateWay,
                     terminalConfig.netSetting.wifi.dns1);
    if (fRet != 0 && cfg->localIPAddress[0] != '\0') {
        strcpy(terminalConfig.netSetting.wifi.localIP, cfg->localIPAddress);
        strcpy(terminalConfig.netSetting.wifi.subnetMask, cfg->subNetworkMask);
        strcpy(terminalConfig.netSetting.wifi.gateWay, cfg->gateWay);
        strcpy(terminalConfig.netSetting.wifi.dns1, cfg->dns1);
    }
    strcpy(terminalConfig.netSetting.wifi.ssid, cfg->ssid);
    strcpy(terminalConfig.netSetting.wifi.password, cfg->password);
    terminalConfig.netSetting.wifi.encryptedMode = cfg->secureModeStatus;
    return terminalConfig_saveFile() ? SUCCESSFULL : FAIL;
}

void wifi_getWifiConnectionConfig(WifiConnectionConfig *cfg) {
    if (!cfg) return;
    strcpy(cfg->ssid, terminalConfig.netSetting.wifi.ssid);
    strcpy(cfg->password, terminalConfig.netSetting.wifi.password);
    strcpy(cfg->localIPAddress, terminalConfig.netSetting.wifi.localIP);
    strcpy(cfg->subNetworkMask, terminalConfig.netSetting.wifi.subnetMask);
    strcpy(cfg->gateWay, terminalConfig.netSetting.wifi.gateWay);
    strcpy(cfg->dns1, terminalConfig.netSetting.wifi.dns1);
    cfg->secureModeStatus = terminalConfig.netSetting.wifi.encryptedMode;
}

void wifi_resetWifiConnectionConfig(void) {
    memset(terminalConfig.netSetting.wifi.ssid, 0, sizeof(terminalConfig.netSetting.wifi.ssid));
    memset(terminalConfig.netSetting.wifi.password, 0, sizeof(terminalConfig.netSetting.wifi.password));
    memset(terminalConfig.netSetting.wifi.localIP, 0, sizeof(terminalConfig.netSetting.wifi.localIP));
    memset(terminalConfig.netSetting.wifi.subnetMask, 0, sizeof(terminalConfig.netSetting.wifi.subnetMask));
    memset(terminalConfig.netSetting.wifi.gateWay, 0, sizeof(terminalConfig.netSetting.wifi.gateWay));
    memset(terminalConfig.netSetting.wifi.dns1, 0, sizeof(terminalConfig.netSetting.wifi.dns1));
    terminalConfig.netSetting.wifi.encryptedMode = 0;
}

/* ==========================================================================
 * 3. Modular DRY Helpers for Connection, DHCP, AP Selection & Config Save
 * ========================================================================== */

static void wifi_buildConnectParam(const WifiInformation *apInfo,
                                   const char *password,
                                   const WifiConnectionConfig *cfg,
                                   unsigned char dhcpStatus,
                                   WifiParameter *outParam) {
    memset(outParam, 0, sizeof(*outParam));

    if (dhcpStatus == STATIC_IP && cfg) {
        outParam->DhcpEnable = 0;
        wifi_copyIPAddressFormatForWifi((unsigned char *)outParam->Ip, (unsigned char *)cfg->localIPAddress);
        wifi_copyIPAddressFormatForWifi((unsigned char *)outParam->Mask, (unsigned char *)cfg->subNetworkMask);
        wifi_copyIPAddressFormatForWifi((unsigned char *)outParam->Gate, (unsigned char *)cfg->gateWay);
        if (cfg->dns1[0] != '\0') {
            wifi_copyIPAddressFormatForWifi((unsigned char *)outParam->Dns, (unsigned char *)cfg->dns1);
        }
    } else {
        outParam->DhcpEnable = 1;
    }

    if (apInfo && password && password[0] != '\0') {
        if (apInfo->SecMode == WLAN_SEC_WEP) {
            outParam->Wep.Idx = 0;
            strncpy(outParam->Wep.Key[0], password, sizeof(outParam->Wep.Key[0]) - 1u);
        } else if (apInfo->SecMode != WLAN_SEC_UNSEC) {
            strncpy(outParam->Wpa, password, sizeof(outParam->Wpa) - 1u);
        }
    }
}

static int wifi_waitForAssociationAndIp(WifiInformation *apInfo,
                                        unsigned char dhcpStatus,
                                        unsigned char *outSignalLevel,
                                        unsigned char allowCancel,
                                        WifiConnectionConfig *outCfg) {
    int status = 0;
    int tries = 0;
    char ip[20] = { 0 };
    char mask[20] = { 0 };
    char gw[20] = { 0 };
    char dns[20] = { 0 };

    while (tries++ < 100) {
        if (allowCancel && keyboard_getKey() == KEYCANCEL) {
            LOG_WARN(LOG_MOD_WIFI, "WiFi association canceled by user");
            return -1;
        }
        status = wifi_getCurrentStatusOfWifiInformation(apInfo);
        if (status != 0) {
            break;
        }
        timer_createDelay(150);
    }

    if (status <= 0) {
        LOG_ERR(LOG_MOD_WIFI, "WiFi association failed/timeout: status=%d ssid='%s'",
                status, apInfo ? apInfo->Ssid : "");
        return -1;
    }

    if (outSignalLevel) {
        *outSignalLevel = (unsigned char)status;
    }

    RouteSetDefault(WIFI_ROUTE_NUM);

    if (dhcpStatus == DHCP_IP) {
        int dhcpTries = 0;
        bool dhcpTriggered = false;
        while (dhcpTries++ < 40) {
            if (allowCancel && keyboard_getKey() == KEYCANCEL) {
                LOG_WARN(LOG_MOD_WIFI, "WiFi DHCP canceled by user");
                return -1;
            }
            memset(ip, 0, sizeof(ip));
            memset(mask, 0, sizeof(mask));
            memset(gw, 0, sizeof(gw));
            memset(dns, 0, sizeof(dns));
            if (NetDevGet(WIFI_ROUTE_NUM, ip, mask, gw, dns) == 0 &&
                ip[0] != '\0' && strcmp(ip, "0.0.0.0") != 0) {
                break;
            }
            if (!dhcpTriggered && dhcpTries == 10) {
                RouteSetDefault(WIFI_ROUTE_NUM);
                DhcpStart();
                dhcpTriggered = true;
            }
            timer_createDelay(150);
        }
    } else {
        NetDevGet(WIFI_ROUTE_NUM, ip, mask, gw, dns);
    }

    LOG_INFO(LOG_MOD_WIFI, "WiFi ready: ssid='%s' sig=%d ip=%s mask=%s gw=%s dns=%s",
             apInfo ? apInfo->Ssid : "", status, ip, mask, gw, dns);

    if (outCfg) {
        if (ip[0] != '\0') {
            strncpy(outCfg->localIPAddress, ip, sizeof(outCfg->localIPAddress) - 1u);
            outCfg->localIPAddress[sizeof(outCfg->localIPAddress) - 1u] = '\0';
        }
        if (mask[0] != '\0') {
            strncpy(outCfg->subNetworkMask, mask, sizeof(outCfg->subNetworkMask) - 1u);
            outCfg->subNetworkMask[sizeof(outCfg->subNetworkMask) - 1u] = '\0';
        }
        if (gw[0] != '\0') {
            strncpy(outCfg->gateWay, gw, sizeof(outCfg->gateWay) - 1u);
            outCfg->gateWay[sizeof(outCfg->gateWay) - 1u] = '\0';
        }
        if (dns[0] != '\0') {
            strncpy(outCfg->dns1, dns, sizeof(outCfg->dns1) - 1u);
            outCfg->dns1[sizeof(outCfg->dns1) - 1u] = '\0';
        }
    }

    if (dhcpStatus == DHCP_IP && (ip[0] == '\0' || strcmp(ip, "0.0.0.0") == 0)) {
        LOG_ERR(LOG_MOD_WIFI, "WiFi DHCP failed to acquire IP on route %d", WIFI_ROUTE_NUM);
        return -2;
    }

    return status;
}

static void wifi_saveVerifiedConfig(WifiConnectionConfig *targetCfg,
                                    const WifiConnectionConfig *assignedCfg,
                                    const WifiInformation *apInfo,
                                    const char *password,
                                    unsigned char dhcpStatus) {
    WifiConnectionConfig toSave;
    memset(&toSave, 0, sizeof(toSave));

    if (apInfo) {
        strncpy(toSave.ssid, apInfo->Ssid, sizeof(toSave.ssid) - 1u);
        toSave.secureModeStatus = (unsigned char)apInfo->SecMode;
    }
    if (password) {
        strncpy(toSave.password, password, sizeof(toSave.password) - 1u);
    }

    if (dhcpStatus == STATIC_IP && targetCfg) {
        memcpy(toSave.localIPAddress, targetCfg->localIPAddress, sizeof(toSave.localIPAddress));
        memcpy(toSave.gateWay, targetCfg->gateWay, sizeof(toSave.gateWay));
        memcpy(toSave.subNetworkMask, targetCfg->subNetworkMask, sizeof(toSave.subNetworkMask));
        memcpy(toSave.dns1, targetCfg->dns1, sizeof(toSave.dns1));
    } else if (assignedCfg) {
        memcpy(toSave.localIPAddress, assignedCfg->localIPAddress, sizeof(toSave.localIPAddress));
        memcpy(toSave.gateWay, assignedCfg->gateWay, sizeof(toSave.gateWay));
        memcpy(toSave.subNetworkMask, assignedCfg->subNetworkMask, sizeof(toSave.subNetworkMask));
        memcpy(toSave.dns1, assignedCfg->dns1, sizeof(toSave.dns1));
    }

    if (targetCfg) {
        *targetCfg = toSave;
    }
    wifi_setWifiConnectionConfig(&toSave);
}

static int wifi_selectApFromList(const WifiInformation *apList, int apCount) {
    int totalPage = (apCount / 5) + (((apCount % 5) == 0) ? 0 : 1);
    int currentPage = 0;
    int totIndex = 0;

    if (!apList || apCount <= 0) return -1;

    while (1) {
        int pageCount = (currentPage == totalPage - 1)
            ? (((apCount % 5) == 0) ? 5 : (apCount % 5))
            : 5;
        int i;

        screen_clear();
        for (i = 0; i < pageCount; ++i) {
            int idx = (currentPage * 5) + i;
            char shortSsid[16] = { 0 };
            char lineBuf[32] = { 0 };

            strncpy(shortSsid, apList[idx].Ssid, sizeof(shortSsid) - 1u);
            sprintf(lineBuf, "%d-%s\n", idx + 1, shortSsid);
            screen_color_gif_stop(0);
            if (i == (totIndex % 5)) {
                screen_arabicFont_setReverseMode(1, 1);
                displayShowText(i, 1, lineBuf);
                screen_arabicFont_setReverseMode(0, 1);
            } else {
                displayShowText(i, 1, lineBuf);
            }
        }

        timer_start(&menuTimer);
        while (!timer_isTimedOut(&menuTimer)) {
            char key = keyboard_getKey();
            if (!key) {
                timer_createDelay(100);
                continue;
            }
            if (key == KEYDOWN && totIndex < apCount - 1) {
                int oldTot = totIndex++;
                if ((oldTot % 5 == 4 && totIndex % 5 == 0) && (currentPage < totalPage)) {
                    currentPage = (currentPage + 1) % totalPage;
                }
                break;
            }
            if (key == KEYUP && totIndex > 0) {
                int oldTot = totIndex--;
                if ((oldTot % 5 == 0 && totIndex % 5 == 4) && (currentPage > 0)) {
                    currentPage = (currentPage - 1) % totalPage;
                }
                break;
            }
            if (key == KEYENTER) {
                return totIndex;
            }
            if (key == KEYCANCEL) {
                return -1;
            }
        }
    }
}

/* ==========================================================================
 * 4. High-Level Wi-Fi Orchestrators (Clean, Short, Easy to Debug)
 * ========================================================================== */

int wifi_searchNetwork(WifiConnectionConfig *thisWifiConnectionConfig,
                       unsigned char dhcpStatus,
                       unsigned char *signalLevel,
                       unsigned char firstTimeFlag,
                       unsigned char hiddenFlag,
                       unsigned char idleFlag) {
    WifiInformation apList[32];
    WifiParameter wifiParam;
    WifiConnectionConfig assignedCfg;
    char wifiPassword[64] = { 0 };
    int selectedIdx = 0;
    int ret;
    int gifNo = 0;

    (void)hiddenFlag;
    memset(apList, 0, sizeof(apList));
    memset(&assignedCfg, 0, sizeof(assignedCfg));
    display_gif_stop(0);

    wifi_closeWifiModule();
    if (wifi_openWifiModule() != 0) {
        showMessageBox(TR("توجه", "Warning"), TR("کاربری", "Connection WiFi Not Found"), MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
        wifi_closeWifiModule();
        return FAIL;
    }

    if (firstTimeFlag == true) {
        int apCount;
        screen_clear();
        gifNo = showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("وای فای", "Connection WiFi Search"), 0, BOTTOM, 0);
        apCount = wifi_scan(apList, 32);
        display_gif_stop(gifNo);
        if (apCount <= 0) {
            showMessageBox(TR("توجه", "Warning"), TR("کاربری", "Connection WiFi Not Found"), MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
            wifi_closeWifiModule();
            return FAIL;
        }

        selectedIdx = wifi_selectApFromList(apList, apCount);
        if (selectedIdx < 0) {
            wifi_closeWifiModule();
            return FAIL;
        }

        if (apList[selectedIdx].SecMode != WLAN_SEC_UNSEC) {
            if (!ui_EnteWifiPass(wifiPassword)) {
                wifi_closeWifiModule();
                return FAIL;
            }
            screen_clear();
            gifNo = showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("رمز وای فای :", "Connecting WiFi"), 0, BOTTOM, 0);
        }
    } else if (thisWifiConnectionConfig) {
        strncpy(apList[0].Ssid, thisWifiConnectionConfig->ssid, sizeof(apList[0].Ssid) - 1u);
        apList[0].SecMode = thisWifiConnectionConfig->secureModeStatus;
        strncpy(wifiPassword, thisWifiConnectionConfig->password, sizeof(wifiPassword) - 1u);
    }

    wifi_buildConnectParam(&apList[selectedIdx], wifiPassword, thisWifiConnectionConfig, dhcpStatus, &wifiParam);
    ret = wifi_connectToWifiInformation(&apList[selectedIdx], &wifiParam);
    if (ret != 0) {
        LOG_ERR(LOG_MOD_WIFI, "WifiConnect failed: ret=%d ssid='%s'", ret, apList[selectedIdx].Ssid);
        display_gif_stop(gifNo);
        showMessageBox(TR("در حال اتصال به وای فای", "Can Not Connect WiFi"), NULL, 0, BOTTOM, DIALOG_SHOW_SLEEP);
        wifi_closeWifiModule();
        return FAIL;
    }

    ret = wifi_waitForAssociationAndIp(&apList[selectedIdx], dhcpStatus, signalLevel,
                                       (unsigned char)(!idleFlag), &assignedCfg);
    display_gif_stop(gifNo);
    if (ret < 0) {
        screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
        showMessageBox(TR("در حال اتصال به وای فای", "Can Not Connect WiFi"), NULL, 0, BOTTOM, DIALOG_SHOW_SLEEP);
        wifi_closeWifiModule();
        return FAIL;
    }

    screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)(signalLevel ? *signalLevel : 1));
    if (idleFlag) {
        return SUCCESSFULL;
    }

    wifi_saveVerifiedConfig(thisWifiConnectionConfig, &assignedCfg, &apList[selectedIdx], wifiPassword, dhcpStatus);
    return SUCCESSFULL;
}

int wifi_searchWifiInIdleMode(WifiConnectionConfig *wifiConnectionConfig,
                              unsigned char dhcpStatus,
                              unsigned char *signalLevel,
                              unsigned char firstTimeFlag,
                              unsigned char hiddenFlag,
                              unsigned char idleFlag) {
    WifiInformation ap;
    WifiParameter wifiParam;
    WifiConnectionConfig assignedCfg;
    char wifiPassword[64] = { 0 };
    int ret;

    (void)firstTimeFlag;
    (void)hiddenFlag;
    memset(&ap, 0, sizeof(ap));
    memset(&assignedCfg, 0, sizeof(assignedCfg));

    wifi_closeWifiModule();
    if (wifi_openWifiModule() != 0) {
        wifi_closeWifiModule();
        return FAIL;
    }

    if (wifiConnectionConfig) {
        strncpy(ap.Ssid, wifiConnectionConfig->ssid, sizeof(ap.Ssid) - 1u);
        ap.SecMode = wifiConnectionConfig->secureModeStatus;
        strncpy(wifiPassword, wifiConnectionConfig->password, sizeof(wifiPassword) - 1u);
    }

    wifi_buildConnectParam(&ap, wifiPassword, wifiConnectionConfig, dhcpStatus, &wifiParam);
    ret = wifi_connectToWifiInformation(&ap, &wifiParam);
    if (ret != 0) {
        LOG_ERR(LOG_MOD_WIFI, "Idle WifiConnect failed: ret=%d ssid='%s'", ret, ap.Ssid);
        wifi_closeWifiModule();
        return FAIL;
    }

    ret = wifi_waitForAssociationAndIp(&ap, dhcpStatus, signalLevel, 0, &assignedCfg);
    if (ret < 0) {
        screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
        wifi_closeWifiModule();
        return FAIL;
    }

    screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)(signalLevel ? *signalLevel : 1));
    if (idleFlag) {
        return SUCCESSFULL;
    }

    wifi_saveVerifiedConfig(wifiConnectionConfig, &assignedCfg, &ap, wifiPassword, dhcpStatus);
    return SUCCESSFULL;
}

int wifi_closeWifi(void) {
    wifi_disConnectFromCurrentWifiInformation();
    wifi_closeWifiModule();
    screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
    return SUCCESSFULL;
}

int wifi_isEstablishedNetwork(void) {
    WifiInformation ap;
    int level;

    memset(&ap, 0, sizeof(ap));
    level = wifi_getCurrentStatusOfWifiInformation(&ap);
    if (level > 0) {
        screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)level);
        return SUCCESSFULL;
    }
    screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
    return FAIL;
}

int wifi_powerOnWifi(unsigned char hiddenFlag, unsigned char searchFlag, unsigned char idleFlag) {
    WifiConnectionConfig cfg;
    unsigned char signalLevel = 0;

    memset(&cfg, 0, sizeof(cfg));
    wifi_getWifiConnectionConfig(&cfg);

    if (idleFlag) {
        return wifi_searchWifiInIdleMode(&cfg, terminalConfig.netSetting.wifi.dhcpFlag,
                                         &signalLevel, searchFlag, hiddenFlag, idleFlag);
    }
    return wifi_searchNetwork(&cfg, terminalConfig.netSetting.wifi.dhcpFlag,
                              &signalLevel, searchFlag, hiddenFlag, idleFlag);
}

int wifi_initializeWifi(unsigned char searchFlag, unsigned char idleFlag) {
    return wifi_powerOnWifi(false, searchFlag, idleFlag);
}

int wifi_refreshWifi(unsigned char mustBeSearched, unsigned char isInIdleMode) {
    return wifi_initializeWifi(mustBeSearched, isInIdleMode);
}
