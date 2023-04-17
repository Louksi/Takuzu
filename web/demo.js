Module.onRuntimeInitialized = () => { start(); }

function printGame(g) {
    var text = "";
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    for (var row = 0; row < nb_rows; row++) {
        for (var col = 0; col < nb_cols; col++) {
            var number = Module._get_number(g, row, col);
            var immutable = Module._is_immutable(g, row, col);
            var empty = Module._is_empty(g, row, col);
            var error = Module._has_error(g, row, col);
            if (number == -1) //changed this
                text += " ";
            else if (immutable && number == 0)
                text += "W";
            else if (immutable && number == 1)
                text += "B";
            else if (number == 0)
                text += "w";
            else if (number == 1)
                text += "b";
            else {
                console.log("what is that:", number);
                text += "?";
            }
        }
        text += "\n";
    }


    // put this text in <div> element with ID 'result'
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}


var canvas = document.getElementById('mycanvas');
var ctx = canvas.getContext('2d');
ctx.save();
var size;
var played = false;

var g;
function start() {
    console.log("call start routine");
    g = Module._new_default();
    console.log(g);
    size = 400 / Module._nb_rows(g);
    const LIGHTBULB = 1;
    Module._play_move(g, 0, 0, LIGHTBULB);
    console.log("g:", typeof g);
    printGame(g);
    //loadImages(g);
    drawCanvas(g);
    canvas.addEventListener('click', canvasLeftClick);
    Module._delete(g);
}

// function loadImages(g) {
//     // load mario image
//     var immutableWhite = new Image();
//     immutableWhite.onload = function () {
//         // draw the image once it has loaded
//         drawCanvas(g);
//     };
//     immutableWhite.src = "immutableWhite.png";

//     var immutableBlack = new Image();
//     immutableBlack.onload = function () {
//         // draw the image once it has loaded
//         drawCanvas(g);
//     };
//     immutableBlack.src = "immutableBlack.png";

//     var white = new Image();
//     white.onload = function () {
//         // draw the image once it has loaded
//         drawCanvas(g);
//     };
//     white.src = "white.png";

//     var black = new Image();
//     black.onload = function () {
//         // draw the image once it has loaded
//         drawCanvas(g);
//     };
//     black.src = "black.png";
// }

function playGameMove(g, row, col) {
    var number = Module._get_number(g, row, col);
    console.log(row, col);

    //console.log(Module._check_move(g, 0, 4, Module._get_square_ZERO()));
    // Module._play_move(g, 0, 4, Module._get_square_ZERO());
    console.log(g);
    if (number == -1) {
        var square = Module._get_square_ZERO();
        Module._play_move(g, 0, 4, 1);
    }
    // if the square that was clicked on is white, then we put a black square
    if (number == 0) {
        Module._play_move(g, row, col, Module._get_square_ONE());
    }
    // if the square that was clicked on is black, then we put an empty square
    if (number == 1) {
        Module._play_move(g, row, col, Module._get_square_EMPTY());
    }

    drawCanvas(g);
    printGame(g);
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
    //var number = Module._get_number(g, row, col);
    playGameMove(g, row, col);

}

function drawCanvas(g) {
    console.log(g);
    let size = 400 / Module._nb_rows(g);
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    for (var row = 0; row < nb_rows; row++) {
        for (var col = 0; col < nb_cols; col++) {
            ctx.fillStyle = '#FFD8BB';
            ctx.fillRect(col * size, row * size, size, size);
            ctx.strokeStyle = '#F6F3E4';
            ctx.strokeRect(col * size, row * size, size, size);
            var number = Module._get_number(g, row, col);
            var immutable = Module._is_immutable(g, row, col);
            var empty = Module._is_empty(g, row, col);
            var error = Module._has_error(g, row, col);
            //if (empty)
            //    ctx.drawImage(immutableWhite, col * size, row * size, size, size);
            //ctx.drawImage(immutableWhite, col * size, row * size, size, size);

            if (immutable && number == 0) {
                ctx.fillStyle = '#F7A399';
                ctx.fillRect(col * size, row * size, size, size);
                //ctx.drawImage(immutableWhite, col * size, row * size, size, size);
            } else if (immutable && number == 1) {
                ctx.fillStyle = '#EF6351';
                ctx.fillRect(col * size, row * size, size, size);
                //ctx.drawImage(immutableBlack, col * size, row * size, size, size);
            } else if (number == 0) {
                ctx.fillStyle = '#F7A399';
                ctx.fillRect(col * size, row * size, size, size);
                //ctx.drawImage(white, col * size, row * size, size, size);
            } else if (number == 1) {
                ctx.fillStyle = '#EF6351';
                ctx.fillRect(col * size, row * size, size, size);
                //ctx.drawImage(black, col * size, row * size, size, size);
            }
        }
    }
    ctx.restore();
}


function callRestart() {
    printGame(g)
    Module._restart(g);
    drawCanvas(g);
}

function callUndo() {
    Module._undo(g);
    drawCanvas(g);
}
function callRedo() {
    Module._redo(g);
    drawCanvas(g);
}
//function callRandom() {
//    Module._random(g);
//}