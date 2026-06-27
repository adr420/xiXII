import {Game} from "./Game.js"

const App = {
    init(){
        GameScreen.width = parseInt(getComputedStyle(GameScreen).width);
        GameScreen.height= parseInt(getComputedStyle(GameScreen).height);
        Game.init(GameScreen);
    }
}

window.onload = App.init.bind(App);