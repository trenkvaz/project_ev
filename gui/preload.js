const { ipcRenderer,  shell} = require('electron');


let stateRule;
let display;
let generatorImages;
let testDisplay;
window.addEventListener('DOMContentLoaded', () => {

    stateRule = new StateRule();
    display = new Display();
    //testDisplay = new TestDisplay(document.getElementById("drawing"));
    generatorImages = new GeneratorImages();


    document.querySelector('.btn_win_close').addEventListener('click',()=>{ipcRenderer.send('set',['close window'])})

    document.querySelector('.btn_win_min_max').addEventListener('click',async ()=>{ipcRenderer.send('set',['min window'])})

    document.querySelector('.btn_random_state').addEventListener('click',
        async ()=>{stateRule.setRandomState((await ipcRenderer.invoke('get', ['getRandomState'])))})

    document.querySelector('.btn_create_state').addEventListener('click',
        async ()=>{stateRule.creatStateEV();})
})

function StateRule(){



      this.setRandomState = (randomState) =>{
          process.stdout.write("setRandomState"+JSON.stringify(randomState)+" \r\n")
          this.randomState = randomState;
          generatorImages.showRandomState(randomState);

      }

      this.creatStateEV = ()=>{
        ipcRenderer.send('set',['creatStateEV',this.randomState])
    }


    /*this.randomState = randomState;
    {   name: randomState_'дата создания'
        energyBlocks = [...[]]
        borders = [четыре стороны 1 проходимо или 0 нет, width, height]
    }  */
    //один блок: тип, х, у - (верх левый),  width, height , количество П, периодичность обновления,  счетчик обновления
    // тип отвечает за цвет заливки 1  - blue
}


function GeneratorImages(){


      this.energyBlocksToImages =(energyBlocks)=>{
          let result = []
          for (let i=0; i<energyBlocks.length; i+=8){
              let block = energyBlocks.slice(i,i+8);
              let colorFill = undefined
              if(block[0]===1)colorFill ='#001a80';
              result.push( {
                  coords:block.slice(1, 5),
                  colorFill:colorFill,
                  colorLine:undefined
              })
          }
          return result;
      }

      this.bordersToImage = (borders)=>{
          return {
              coords:[0,0,borders[4],borders[5]],
              colorFill:undefined,
              colorLine:'#001a80'
          }
      }


      this.showRandomState = (randomState)=>{
          let size = {
              width:randomState.borders[4],
              height:randomState.borders[5]
          }
          let staticImages = this.energyBlocksToImages(randomState.energyBlocks);
          staticImages.push(this.bordersToImage(randomState.borders))
          display.initCanvas(size);
          display.mainDraw(staticImages,null)
      }

}





function Display() {



    this.initCanvas = (size)=>{
        this.mainCanvas = document.getElementById("drawing");
        process.stdout.write("this.initCanvas size "+JSON.stringify(size)+"\r\n")
        this.mainCtx = this.mainCanvas.getContext("2d");
        this.screenshotPlace = document.querySelector('.screenshot_place')
        this.size = size;
        this.mainCanvas.width = size.width;
        this.mainCanvas.height = size.height;
    }

    function testdraw(ctx){
        ctx.beginPath();
        //ctx.rect(...coords);
        ctx.rect(100,100,300,300);
        ctx.strokeStyle = '#001a80'
        ctx.lineWidth = 2
        ctx.lineCap = "butt"
        //ctx.fillStyle = '#001a80'
        //ctx.fill();   // Закрасит квадрат синим цветом
        ctx.stroke();
    }


   this.drawRectWithMask = (ctx,coords,colorFill,colorLine)=>{
       process.stdout.write("this.drawRectWithMask "+ctx+"  "+ coords +" "+ colorFill +" "+ colorLine +"\r\n")
       ctx.save();
       ctx.beginPath();
       ctx.rect(...coords);
       //ctx.rect(100,100,300,300);
// 2. Закрашиваем его (по желанию)
       if(colorFill){
           ctx.fillStyle = colorFill;
           ctx.fill();
       }
// 3. ПРЕВРАЩАЕМ В МАСКУ
       ctx.clip();
// 4. Рисуем рамку толщиной 20 пикселей
       if(colorLine){
           ctx.lineWidth = 3;
           ctx.strokeStyle = colorLine;

       }
       ctx.stroke();
       ctx.restore();
    }

    this.drawStatic = (staticImages)=>{
        this.staticCanvas = document.createElement('canvas');
        this.staticCanvas.width = this.size.width;
        this.staticCanvas.height = this.size.height;
        this.staticCtx = this.staticCanvas.getContext('2d');
        /*try {
            testdraw(this.mainCtx)
            process.stdout.write("this.staticCanvas.toDataURL(): " + this.mainCanvas.toDataURL() + "\r\n");
        } catch (e) {
            process.stdout.write("error this.staticCanvas.toDataURL(): " + e + "\r\n");
        }*/

        for(let i=0; i<staticImages.length; i++){
            let image = staticImages[i];
            this.drawRectWithMask(this.staticCtx,image.coords,image.colorFill,image.colorLine);
        }
    }


    this.mainDraw = (staticImages,refreshImages) =>{
        process.stdout.write("this.mainDraw staticImages "+JSON.stringify(staticImages)+"\r\n")
        if(staticImages){
            this.drawStatic(staticImages);
        }
        this.mainCtx.clearRect(0, 0, this.mainCanvas.width, this.mainCanvas.height);
        this.mainCtx.drawImage(this.staticCanvas, 0, 0);
    }
}
