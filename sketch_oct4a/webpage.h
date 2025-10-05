#ifndef WEBPAGE_H
#define WEBPAGE_H

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>OIIA Spinner</title>
  <style>
    body { text-align: center; font-family: Arial; }
    button { padding: 10px 20px; margin: 5px; font-size: 16px; }
    #timer, #status { font-size: 20px; margin-top: 20px; }
    video { width:200px; height:200px; margin:20px auto; display:block; }
  </style>
</head>
<body>
  <h1>OIIA Spinner</h1>

  <!-- ใช้วิดีโอจาก Google Drive direct link -->
  <video id="catGif" loop>
    <source src="https://drive.google.com/uc?export=download&id=1jxCKxBDhuetAt2gmDyArkxyyRJtYa2X9" type="video/mp4">
  </video>

  <div id="timer">00:00:00</div>
  <div id="status">Cat stopped</div>

  <button onclick="runCat()">Run</button>
  <button onclick="stopCat()">Stop</button>
  <button onclick="speedUp()">Speed Up</button>
  <button onclick="resetCat()">Reset</button>

  <script>
    let running = false;
    let seconds = 0;
    let timerInterval;
    let speedLevel = 1; // 1 = x1, 2 = x2, 3 = x3
    const catGif = document.getElementById("catGif");

    function updateTimer() {
      seconds++;
      let hrs = String(Math.floor(seconds / 3600)).padStart(2,'0');
      let mins = String(Math.floor((seconds % 3600) / 60)).padStart(2,'0');
      let secs = String(seconds % 60).padStart(2,'0');
      document.getElementById("timer").innerText = `${hrs}:${mins}:${secs}`;
    }

    function runCat() {
      if(!running){
        running = true;
        document.getElementById("status").innerText = "Cat running";
        catGif.play();
        timerInterval = setInterval(updateTimer, 1000);
      }
    }

    function stopCat() {
      if(running){
        running = false;
        document.getElementById("status").innerText = "Cat stopped";
        catGif.pause();
        clearInterval(timerInterval);
      }
    }

    function speedUp() {
      if(running){
        speedLevel++;
        if(speedLevel > 3) speedLevel = 1;
        catGif.playbackRate = speedLevel;
        document.getElementById("status").innerText = "Speed x" + speedLevel;
      }
    }

    function resetCat() {
      running = false;
      clearInterval(timerInterval);
      seconds = 0;
      document.getElementById("timer").innerText = "00:00:00";
      document.getElementById("status").innerText = "Cat reset";
      catGif.pause();
      catGif.currentTime = 0;
      speedLevel = 1;
      catGif.playbackRate = 1;
    }
  </script>
</body>
</html>
)rawliteral";

#endif
