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
            if (empty)
                text += " ";
            else if (immutable && number == 0)
                text += "W";
            else if (immutable && number == 1)
                text += "B";
            else if (number == 0)
                text += "w";
            else if (number == 1)
                text += "b";
            else text += "?";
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
var g;
var size;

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
    var number = Module._get_number(g, row, col);
    if (number == -1) {
        console.log(Module._get_S_ZERO);
        Module._play_move(g, row, col, 0);
    }
    // if the square that was clicked on is white, then we put a black square
    if (number == 0) {
        Module._play_move(g, row, col, Module.S_ONE);
    }
    // if the square that was clicked on is black, then we put an empty square
    if (number == 1) {
        Module._play_move(g, row, col, Module.S_EMPTY);
    }

    drawCanvas(g);
    printGame(g);
}

function drawCanvas(g) {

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


canvas.addEventListener('click', canvasLeftClick);        // left click event

function start() {
    console.log("call start routine");
    g = Module._new_default();

    size = 400 / Module._nb_rows(g);
    const LIGHTBULB = 1;
    Module._play_move(g, 0, 0, LIGHTBULB);
    printGame(g);
    //loadImages(g);

    drawCanvas(g);


    Module._delete(g);
}