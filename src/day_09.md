https://www.reddit.com/r/adventofcode/comments/1ygn227/2026_day_9_part_1_clarification_if_youre_confused/

```js
(function() {
  [...document.getElementsByTagName('code')].forEach(
    e => e.innerHTML = e.innerHTML
    .replaceAll('.', '·')
    .replaceAll('#', '█')
    .replaceAll('7', '┐')
    .replaceAll('F', '┌')
    .replaceAll('L', '└')
    .replaceAll('J', '┘')
    .replaceAll('-', '─')
    .replaceAll('|', '│'));
})()
```