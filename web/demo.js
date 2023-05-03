Module.onRuntimeInitialized = () => { start(); }



var canvas = document.getElementById('mycanvas');
var ctx = canvas.getContext('2d');
ctx.save();
var size;
var game;
var min = Math.min(window.innerWidth, window.innerHeight);

canvas.height = 0.7 * min;
canvas.width = 0.7 * min;
canvas.addEventListener('click', canvasLeftClick);
document.addEventListener('keydown', canvasKeyPress);


var immutableWhite = new Image();
immutableWhite.src = "immutableWhite.png";

var immutableBlack = new Image();
immutableBlack.src = "immutableBlack.png";

var white = new Image();
white.src = "white.png";

var black = new Image();
black.src = "black.png";

var error1 = new Image();
error1.src = "error.png";


function drawCanvas(g) {

    //size = 400 / Module._nb_rows(game);
    //if (size < 66) size = 66;
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    console.log(nb_rows, nb_cols);
    console.log(nb_rows, nb_cols);
    console.log(nb_rows, nb_cols);
    console.log(nb_rows, nb_cols);
    console.log(nb_rows, nb_cols);

    ctx.lineWidth = 8;
    ctx.strokeStyle = '#F6F3E4';
    OriginX = (canvas.width / 2) - (nb_cols / 2) * size; //- GridThickness / 2;

    OriginY = (canvas.height / 2) - (nb_rows / 2) * size; ///- GridThickness / 2;

    for (var row = 0; row < nb_rows; row++) {
        for (var col = 0; col < nb_cols; col++) {
            ctx.fillStyle = '#FFD8BB';
            //ctx.fillRect(col * size, row * size, size, size);

            ctx.strokeStyle = '#F6F3E4';
            ctx.lineWidth = 4;
            ctx.strokeRect(OriginX + col * size, OriginY + row * size, size, size);
            var number = Module._get_number(g, row, col);
            var immutable = Module._is_immutable(g, row, col);
            var empty = Module._is_empty(g, row, col);
            var error = Module._has_error(g, row, col);

            //if (empty)
            //    ctx.drawImage(immutableWhite, col * size, row * size, size, size);
            //ctx.drawImage(immutableWhite, col * size, row * size, size, size);
            if (immutable && number == 0) {
                //ctx.fillStyle = '#F7A399';
                //ctx.fillRect(col * size, row * size, size, size);
                ctx.drawImage(immutableWhite, OriginX + col * size + ctx.lineWidth / 2, OriginY + row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            } else if (immutable && number == 1) {
                //ctx.fillStyle = '#EF6351';
                //ctx.fillRect(col * size, row * size, size, size);
                ctx.drawImage(immutableBlack, OriginX + col * size + ctx.lineWidth / 2, OriginY + row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            } else if (number == 0) {
                //ctx.fillStyle = '#F7A399';
                //ctx.fillRect(col * size, row * size, size, size);
                ctx.drawImage(white, OriginX + col * size + ctx.lineWidth / 2, OriginY + row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            } else if (number == 1) {
                //ctx.fillStyle = '#EF6351';
                //ctx.fillRect(col * size, row * size, size, size);
                ctx.drawImage(black, OriginX + col * size + ctx.lineWidth / 2, OriginY + row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            } else {
                ctx.fillRect(OriginX + col * size + ctx.lineWidth / 2, OriginY + row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            }

            if (error) {
                ctx.drawImage(error1, OriginX + col * size + ctx.lineWidth / 2, OriginY + row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            }
        }
    }
    ctx.lineWidth = 4;
    ctx.strokeRect(OriginX, OriginY, nb_cols * size, nb_rows * size);
    ctx.restore();
}


/* ******************** event callback ******************** */

function canvasLeftClick(event) {
    // get the rectangle where the canvas is
    var rect = canvas.getBoundingClientRect();
    // get the coordiates of the clic in the canvas
    var x = event.clientX - OriginX - rect.left;
    var y = event.clientY - OriginY - rect.top;

    // Get game rows and columns
    var nb_rows = Module._nb_rows(game);
    var nb_cols = Module._nb_cols(game);
    // Calculate the row and column indices of the clicked square
    var col = Math.floor(x / size);
    var row = Math.floor(y / size);
    playGameMove(game, row, col);

    // after played, check game is over
    // DK if we write it here or in playmove, AOK here but is it the right place?
    // callIsOver()
    if (callIsOver()) {
        text = "You Won! Congratulations!";
        var elm = document.getElementById('result');
        elm.innerHTML = text;
    }
    else{
        var empty = false;
        for (var row = 0; row < nb_rows; row++) {
            for (var col = 0; col < nb_cols; col++) {
                if (Module._is_empty(game, row, col)){
                    empty = true;
                }
            }
        }
        if (!empty){
            text = "Sorry,\nthere is no solution to the actual game.\nYou lost!";
            var elm = document.getElementById('result');
            elm.innerHTML = text;
        }
    }
}

function canvasKeyPress(event) {
    switch (event.key) {
        case 'h':
            callHelp();
            break;
        case 'z':
            callUndo();
            break;
        case 'y':
            callRedo();
            break;
        case 'r':
            callRestart();
            break;
        case 'R':
            callRandom();
            break;
        case 's':
            callSolve();
            break;
        default:
            // do something if none of the above cases match
            break;
    }
}


function playGameMove(g, i, j) {
    var immutable = Module._is_immutable(g, i, j);
    if (!immutable) {
        var number = Module._get_number(g, i, j);
        if (number == -1) {
            Module._play_move(g, i, j, Module._get_square_ZERO());
            text = "Playing a white square";
        }
        // if the square that was clicked on is white, then we put a black square
        if (number == 0) {
            Module._play_move(g, i, j, Module._get_square_ONE());
            text = "Playing a black square";
        }
        // if the square that was clicked on is black, then we put an empty square
        if (number == 1) {
            Module._play_move(g, i, j, Module._get_square_EMPTY());
            text = "Playing an empty square";
        }
        drawCanvas(g);
    } else {
        text = "Can't play on immutable square . \nPress 'help' button to show the helper";
        // put this text in <div> element with ID 'result'
    }
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}


function text1() {
    const wrapping = document.getElementById("top-right").querySelectorAll("p")[0];
    wrapping.innerHTML = "Wrapping : "
    if (getWrapping() == 0) {
        wrapping.innerHTML += "false";
    } else {
        wrapping.innerHTML += "true";
    }

    const unique = document.getElementById("top-right").querySelectorAll("p")[1];
    unique.innerHTML = "Unique  : "
    if (getUnique() == 0) {
        unique.innerHTML += "false";
    } else {
        unique.innerHTML += "true";
    }
    console.log(wrapping, unique);
}


function callRestart() {
    Module._restart(game);
    drawCanvas(game);
    text = "We are now restarting the game";
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}


function callUndo() {
    Module._undo(game);
    drawCanvas(game);
    text = "Undo";
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}


function callRedo() {
    Module._redo(game);
    drawCanvas(game);
    text = "Redo";
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}


function callRandom() {
    game = Module._new_random();
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    drawCanvas(game);
    text = "Random";
    var elm = document.getElementById('result');
    elm.innerHTML = text;
    text1();

}

function getWrapping() {
    // Your code to get the wrapping text goes here
    return Module._get_wrapping(game);
}

function getUnique() {
    // Your code to get the wrapping text goes here
    return Module._get_unique(game);
}

function callSolve() {
    Module._restart(game);
    Module._solve(game);
    drawCanvas(game);
    text = "Here is the solution !";
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}


function callHelp() {
    text = "To change the state of a tile , click on it :)\n" +
        "- R : Restart             - H : Display help\n" +
        "- Shift+R : Random     - Z : Undo           \n" +
        "- Y : Redo                - S : Solve the game";
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}

window.addEventListener('resize', resizeCanvas, false);

function resizeCanvas() {
    // Set the canvas size to the new window size
    let min = Math.min(window.innerWidth, window.innerHeight);
    canvas.width = 0.7 * min;
    canvas.height = 0.7 * min;
    size = (canvas.width - 2) / Module._nb_rows(game);

    // Redraw any content that you want to resize
    drawCanvas(game);
}


function start() {
    game = Module._new_default();

    text1();
    size = (canvas.width - 2) / Module._nb_rows(game);
    if (size < 66) size = 66;
    drawCanvas(game);

    //Module._delete(game);
}



// added these functions
function callIsOver() {
    return Module._is_over(game);
}




function callNbSol() {
    return Module._nb_solutions(game);
}



// ***** Get Game Parameters ***** //
/*
function getParams() {
    return {
      nb_rows: Module._nb_rows(g),
      nb_cols: Module._nb_cols(g),
      wrapped: Module._is_wrapping(g),
      unique: Module._is_unique(g)
    };
}

const params = document.getElementById('gameparams');
const ret = getParams();
params.innerHTML = "Here are the current game parameters:\n  Nb rows: "+ret.nb_rows+"\n  Nb columns: "+ret.nb_cols+"\n  wrapping: "+ret.wrapped+"\n  unique: "+ret.unique+"\n";
*/