Module.onRuntimeInitialized = () => { start(); }



var canvas = document.getElementById('mycanvas');
var ctx = canvas.getContext('2d');
ctx.save();
var size;
var game;

canvas.addEventListener('click', canvasLeftClick);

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
    let size = 400 / Module._nb_rows(g);
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    ctx.lineWidth = 8;
    ctx.strokeStyle = '#F6F3E4';

    for (var row = 0; row < nb_rows; row++) {
        for (var col = 0; col < nb_cols; col++) {
            ctx.fillStyle = '#FFD8BB';
            //ctx.fillRect(col * size, row * size, size, size);

            ctx.strokeStyle = '#F6F3E4';
            ctx.lineWidth = 4;
            ctx.strokeRect(col * size, row * size, size, size);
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
                ctx.drawImage(immutableWhite, col * size + ctx.lineWidth / 2, row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            } else if (immutable && number == 1) {
                //ctx.fillStyle = '#EF6351';
                //ctx.fillRect(col * size, row * size, size, size);
                ctx.drawImage(immutableBlack, col * size + ctx.lineWidth / 2, row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            } else if (number == 0) {
                //ctx.fillStyle = '#F7A399';
                //ctx.fillRect(col * size, row * size, size, size);
                ctx.drawImage(white, col * size + ctx.lineWidth / 2, row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            } else if (number == 1) {
                //ctx.fillStyle = '#EF6351';
                //ctx.fillRect(col * size, row * size, size, size);
                ctx.drawImage(black, col * size + ctx.lineWidth / 2, row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            } else {
                ctx.fillRect(col * size + ctx.lineWidth / 2, row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);
            }

            if (error) {
                ctx.drawImage(error1, col * size + ctx.lineWidth / 2, row * size + ctx.lineWidth / 2, size - ctx.lineWidth, size - ctx.lineWidth);

            }
        }
    }
    ctx.lineWidth = 8;
    ctx.strokeRect(0, 0, nb_rows * size, nb_cols * size);
    ctx.restore();
}

/* ******************** event callback ******************** */
function canvasLeftClick(event) {
    // get the rectangle where the canvas is 
    var rect = canvas.getBoundingClientRect();
    // get the coordiates of the clic in the canvas
    var x = event.clientX - rect.left;
    var y = event.clientY - rect.top;

    // Calculate the row and column indices of the clicked square
    var col = Math.floor(x / size);
    var row = Math.floor(y / size);

    playGameMove(game, row, col);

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
        text = "Can't play on immutable square . Press 'help' button to show the helper";
        // put this text in <div> element with ID 'result'
    }
    var elm = document.getElementById('result');
    elm.innerHTML = text;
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
//function callRandom() {
//    Module._random(g);
//}
function callSolve() {
    Module._solve(game);
    drawCanvas(game);
    text = "Here is the solution !";
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}

function callHelp() {
    text = "To change the state of a tile , click on it :)\n" +
        "- Q : Quit         - H : Display help\n" +
        "- R : Restart             - Z : Undo\n" +
        "- Y : Redo     - S : Save the game";
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}

function start() {
    console.log("call start routine");
    game = Module._new_default();

    size = 400 / Module._nb_rows(game);
    drawCanvas(game);
    //Module._delete(game);
}