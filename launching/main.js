const { app, BrowserWindow,Tray,nativeImage,Menu,globalShortcut, screen, ipcMain,
    desktopCapturer, dialog} = require('electron')
const fs = require('fs');
const os = require('os')
const path = require("path");
const logElectron = require('electron-log/main')
const moment = require("moment-timezone");
const js_module_ev = require('../node-apis/ev_node_api_dev/build/Release/js_module_ev')









async function initAll(){
        logElectron.info("app.getAppPath():"+app.getAppPath()+"    __dirname:"+__dirname+"    process.cwd():"+process.cwd())
        try {
            const stateRule = new (require("../managements/state_rule"))(moment,js_module_ev);
            const mainWindow = new (require("../gui/main_window"))(BrowserWindow,ipcMain,dialog,screen,path,null,null,null,null,stateRule,app);
            await mainWindow.openMainWindow()
        } catch (e) {
            logElectron.error('initAll() '+e)
        }
}


app.on('ready',async () => {initAll()})

app.on('window-all-closed', (event) => {app.quit()})








//JSON format ctrl+shift+alt+L



