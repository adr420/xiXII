let currPlyr = "X";
let cellElems = document.querySelectorAll(".cell");
let filled = 0;

function crosses(arrTo, arrCrsr) {
  if (arrTo.length < arrCrsr.length) return false;
  let o = 0;

  for (let i = 0; i < arrTo.length; i++) {
    if (arrTo[i] == arrCrsr[o]) {
      o++;
    }
  }

  return o == arrCrsr.length;
}

function checkWin(board) {
  xArr = [];
  oArr = [];
  winCases = [
    [0, 1, 2],
    [3, 4, 5],
    [6, 7, 8],
    [0, 3, 6],
    [1, 4, 7],
    [2, 5, 8],
    [0, 4, 8],
    [2, 4, 6],
  ];
  board.forEach((elem, i) => {
    if (elem.innerHTML == "X") {
      xArr.push(i);
    } else if (elem.innerHTML == "O") {
      oArr.push(i);
    }
  });

  for (let i = 0; i < 8; i++) {
    if (crosses(xArr, winCases[i])) {
      return "X";
    }
    if (crosses(oArr, winCases[i])) {
      return "O";
    }
  }

  return;
}

function endTheme(color) {
  document.documentElement.style.setProperty("--themeColor", color);
  cellElems.forEach((elem) => {
    elem.style.color = color;
    elem.onclick = null;
  });
}

cellElems.forEach((elem) => {
  elem.onclick = () => {
    if (currPlyr == "X") {
      elem.innerHTML = "X";
      elem.style.color = "var(--xColor)";
      state.innerText = `O's turn`;

      currPlyr = "O";
    } else {
      elem.style.color = "var(--oColor)";
      elem.innerHTML = "O";
      state.innerText = `X's turn`;

      currPlyr = "X";
    }
    elem.onclick = null;
    filled++;
    let win_man = checkWin(cellElems);

    if (win_man == "X" || win_man == "O") {
      if (win_man == "X") {
        state.innerHTML = "X won";
        endTheme("var(--xColor)");
      } else {
        state.innerHTML = "O won";
        endTheme("var(--oColor)");
      }
    } else if (filled == 9) {
      state.innerHTML = "Draw";
      endTheme("#9f9f9f");
    }
  };
});
