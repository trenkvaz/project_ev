


module.exports = StateRule = function (moment,js_module_ev){

    function getRandomInt(min, max) {
        return Math.floor(Math.random() * (max - min + 1)) + min;
    }

    this.getRandomState = async function (){
        let energyBlocks = []
        let randomNumEnergyBlocks = 8;
        let adding = 0;
        for(let i=0; i<randomNumEnergyBlocks; i++){
            let block = [1,getRandomInt(adding,adding+100),getRandomInt(0,400),40,60,10,10,0]
            adding+=100;
            energyBlocks.push(...block);
        }
         return {
             name:"randomState_"+moment().tz("Europe/Moscow").format('DD.MM.YY HH:mm:ss'),
             borders:[0,0,0,0,800,500],
             energyBlocks:energyBlocks
         }
    }

    this.creatStateEV = function (state) {
        console.log("this.creatStateEV state",JSON.stringify(state))
        let res = js_module_ev.creatStateEV(state);
        console.log("this.creatStateEV "+res)
    }

}
