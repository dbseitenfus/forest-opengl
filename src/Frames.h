//********************************************************
// Cesar Tadeu Pozzer
// 09/2009
// UFSM
// pozzer@inf.ufsm.br
//********************************************************

#ifndef _FRAMES_H___
#define _FRAMES_H___

#include <stdio.h>
#include <chrono>

#define UPDATE_RATE 30   //milisegundos

class Frames {
   std::chrono::steady_clock::time_point t1, t2;
   long    cont_frames;

public:
  static float fps;
  float fps_old;
   Frames() {
      t1 = std::chrono::steady_clock::now();
	  cont_frames = 0;
      fps_old = 20; //valor inicial
   }

   /**
    Este metodo deve ser chamado uma unica vez a cada atualizacao de tela
    Retorna o fps da aplicacao. Altere o valor de UPDATE_RATE para diferentes
    tempos de atualizacao.
   */
   void calculateFps(){
      double tempo;
      t2 = std::chrono::steady_clock::now();
      tempo  = std::chrono::duration<double, std::milli>(t2 - t1).count();  //milisegundos
      cont_frames++;

      //apos UPDATE_RATE milisegundos, atualiza o framerate
      if( tempo > UPDATE_RATE ) {
         t1 = t2;
         fps = cont_frames / (tempo/1000.0);
         cont_frames = 0;
         fps_old = fps;
      }

      //se nao foi decorrido UPDATE_RATE milisegundos, retorna a taxa antiga
      fps = fps_old;
   }
};

float Frames::fps;


#endif
