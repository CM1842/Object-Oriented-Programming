const boardElement = document.querySelector('#board');
const attemptsElement = document.querySelector('#attempts');
const pairsElement = document.querySelector('#pairs');
const statusElement = document.querySelector('#status');
const newGameButton = document.querySelector('#new-game');

let firstCard = null;
let secondCard = null;
let attempts = 0;
let matchedPairs = 0;
let locked = false;
let mismatchTimer = null;

function createDeck() {
  const deck = [];
  for (let number = 1; number <= 8; number += 1) {
    deck.push(number, number);
  }
  for (let i = deck.length - 1; i > 0; i -= 1) {
    const j = Math.floor(Math.random() * (i + 1));
    [deck[i], deck[j]] = [deck[j], deck[i]];
  }
  return deck;
}

function updateScore() {
  attemptsElement.textContent = attempts;
  pairsElement.textContent = matchedPairs;
}

function reveal(card) {
  card.classList.add('is-revealed');
  card.setAttribute('aria-label', `Square, number ${card.dataset.number}`);
  card.innerHTML = `<span class="card-number">${card.dataset.number}</span>`;
}

function hide(card) {
  card.classList.remove('is-revealed');
  card.setAttribute('aria-label', 'Hidden square');
  card.innerHTML = '';
}

function finishTurn() {
  firstCard = null;
  secondCard = null;
  locked = false;
}

function chooseCard(event) {
  const card = event.currentTarget;
  if (locked || card.disabled || card === firstCard) return;

  reveal(card);
  if (!firstCard) {
    firstCard = card;
    statusElement.textContent = 'Choose one more square.';
    return;
  }

  secondCard = card;
  attempts += 1;
  updateScore();
  locked = true;

  if (firstCard.dataset.number === secondCard.dataset.number) {
    firstCard.classList.add('is-matched');
    secondCard.classList.add('is-matched');
    firstCard.disabled = true;
    secondCard.disabled = true;
    matchedPairs += 1;
    updateScore();
    if (matchedPairs === 8) {
      statusElement.textContent = `You found all pairs in ${attempts} attempts!`;
      finishTurn();
      return;
    }
    statusElement.textContent = 'Match! Those squares will stay revealed.';
    finishTurn();
    return;
  }

  statusElement.textContent = 'No match. The numbers will hide shortly.';
  mismatchTimer = window.setTimeout(() => {
    hide(firstCard);
    hide(secondCard);
    mismatchTimer = null;
    statusElement.textContent = 'Try another pair.';
    finishTurn();
  }, 900);
}

function startGame() {
  if (mismatchTimer !== null) {
    window.clearTimeout(mismatchTimer);
    mismatchTimer = null;
  }
  firstCard = null;
  secondCard = null;
  attempts = 0;
  matchedPairs = 0;
  locked = false;
  updateScore();
  statusElement.textContent = 'Pick any square to begin.';
  boardElement.replaceChildren();

  for (const number of createDeck()) {
    const card = document.createElement('button');
    card.className = 'card';
    card.type = 'button';
    card.dataset.number = number;
    card.setAttribute('aria-label', 'Hidden square');
    card.addEventListener('click', chooseCard);
    boardElement.append(card);
  }
}

newGameButton.addEventListener('click', startGame);
startGame();
