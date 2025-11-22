// Simple web tic-tac-toe (2 players same device)
const boardEl = document.getElementById('board');
const statusEl = document.getElementById('status');
const restartBtn = document.getElementById('restart');
const downloadCppBtn = document.getElementById('download-cpp');

let board = Array(9).fill(null);
let turn = 'X';
let over = false;

function createBoard(){
  boardEl.innerHTML = '';
  for(let i=0;i<9;i++){
    const cell = document.createElement('div');
    cell.className = 'cell';
    cell.dataset.index = i;
    cell.addEventListener('click', onClickCell);
    boardEl.appendChild(cell);
  }
  updateStatus();
}
function onClickCell(e){
  if(over) return;
  const idx = Number(e.currentTarget.dataset.index);
  if(board[idx]) return; // occupied
  board[idx] = turn;
  render();
  if(checkWin()){
    over = true;
    statusEl.textContent = `Player ${turn} wins!`;
    animateWin();
    return;
  }
  if(board.every(Boolean)){
    over = true;
    statusEl.textContent = "It's a draw.";
    return;
  }
  turn = turn === 'X' ? 'O' : 'X';
  updateStatus();
}
function updateStatus(){
  statusEl.textContent = `Player ${turn}'s turn`;
}
function render(){
  for(let i=0;i<9;i++){
    const cell = boardEl.children[i];
    cell.textContent = board[i] ? board[i] : '';
    cell.classList.toggle('x', board[i]==='X');
    cell.classList.toggle('o', board[i]==='O');
  }
}
function checkWin(){
  const lines = [
    [0,1,2],[3,4,5],[6,7,8],
    [0,3,6],[1,4,7],[2,5,8],
    [0,4,8],[2,4,6]
  ];
  for(const [a,b,c] of lines){
    if(board[a] && board[a] === board[b] && board[b] === board[c]){
      // highlight win cells
      [a,b,c].forEach(i=>boardEl.children[i].classList.add('win'));
      return true;
    }
  }
  return false;
}
function animateWin(){
  // small flash animation
  let i=0;
  const t = setInterval(()=>{
    boardEl.style.transform = `scale(${1 + 0.02 * Math.sin(i)})`;
    i++;
    if(i>12){
      clearInterval(t);
      boardEl.style.transform = '';
    }
  }, 60);
}
restartBtn.addEventListener('click', ()=>{
  board = Array(9).fill(null);
  turn = 'X';
  over = false;
  [...boardEl.children].forEach(c => c.classList.remove('win'));
  render(); updateStatus();
});
downloadCppBtn.addEventListener('click', ()=>{
  // replace with actual link to your cpp file in the repo after you upload
  const url = 'YOUR_CPP_FILE_PATH_HERE'; // update when uploading
  window.open(url, '_blank');
});

createBoard();
