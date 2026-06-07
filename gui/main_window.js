

module.exports = MainWindow = function (BrowserWindow,ipcMain, dialog, screen, path, settings,moment,fs,globalShortcut,stateRule,app){

    this.openMainWindow = async function (){
        let that = this
        let mainWindow = new BrowserWindow({
            x:0,
            y:0,
            width: 1980,
            height: 1080,
            useContentSize:true,
            frame:false,
            transparent: true,
           // opacity:1,
            webPreferences: {
                //webSecurity: false,
                nodeIntegration:true,
                contextIsolation:false,
                preload: path.join(__dirname, 'preload.js')
            },
            //skipTaskbar: false,
            resizable:false,
            //fullscreen: true
            show:true
        })


        await mainWindow.loadFile(path.join(__dirname, 'index.html'))
        function closeWindow() {
             removeListeners()
             mainWindow.destroy()
             app.quit();
        }


        //editWindow.setAlwaysOnTop(true, 'screen');
        // передача массива первым идет адрес, дальше аргументы
        ipcMain.on('set',(event,args)=>{
           console.log("ipcMain.on set "+args)
           if(args[0]==='close window') closeWindow()
           else if(args[0]==='min window') mainWindow.minimize()
           else if(args[0]==='creatStateEV'){
               stateRule.creatStateEV(args[1])
           }
        })


        ipcMain.handle('get', async (event, args) => {
            if(args[0]==='getRandomState'){
                return await stateRule.getRandomState();
            }
        });





        function removeListeners(){
            console.log('removeListeners editor')
            ipcMain.removeAllListeners('set')
            ipcMain.removeAllListeners('get')
        }
    }


}

