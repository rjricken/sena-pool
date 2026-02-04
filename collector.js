// Use this to collect numbers from the details view of the selected Bolão.
(function collect() {
  const games = Array.from(document.querySelectorAll(".escolhe-numero").values())
    .map(elem => Array.from(elem.querySelectorAll("li > a").values())
    .map(e => e.text));

  const result = games.filter(g => g.length)
    .map(game => game.reduce((result, cur) => result + cur + " ", ""))
    .reduce((result, cur) => result + cur + "\n", "");

    console.log(result);
})();

