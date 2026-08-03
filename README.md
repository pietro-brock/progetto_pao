# progetto_pao
In questo progetto ho sviluppato un activity manager con un calendario
Per compilare il progetto serve avere docker installato e buildare il container con 
docker build -t unipd-oop/qt-env:2025 .
poi va runnato il docker con questo comando 
docker run -it --rm \
  -v "$(pwd):/home/student/activity_manager" \
  -w /home/student/activity_manager \
  -e DISPLAY=$DISPLAY \
  -e WAYLAND_DISPLAY=$WAYLAND_DISPLAY \
  -e XDG_RUNTIME_DIR=$XDG_RUNTIME_DIR \
  -v /tmp/.X11-unix:/tmp/.X11-unix \
  -v /mnt/wslg:/mnt/wslg \
  unipd-oop/qt-env:2025


  Infine una volta dentro il container fare
  qmake6
  make
  ./build/AgendaApp
