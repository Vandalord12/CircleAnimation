#include <stdio.h>
#include <stdbool.h> //boolean variables
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

void print_ascii(uint8_t bitmap[8]);
void animate_circle(uint8_t circle[8], int incr);
void printspaces(int num);
uint8_t* create_frame();
uint8_t* edit_frame(uint8_t *frame,int x, int y, int trail_size);

// Define the 8x8 bitmap for Pac-Man (simplified)
uint8_t pacman[8] = {
    0b00111100,  //   ****  
    0b01111110,  //  ****** 
    0b11111111,  // ********
    0b11111000,  // *****   
    0b11111000,  // *****   
    0b11111111,  // ********
    0b01111110,  //  ****** 
    0b00111100   //   ****  
};

uint8_t circle[8] = {
    0b00111100,//     # # # #    
    0b01000010,//   #         #  
    0b10000001,// #             # 
    0b10000001,// #             # 
    0b10000001,// #             # 
    0b10000001,// #             # 
    0b01000010,//   #         #   
    0b00111100 //     # # # #   
};

uint8_t frame[8] = {
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000
};

int main(void) {

  while (true) {
   animate_circle(circle, 50000); 
  }
  
  return 1;

}


void print_ascii(uint8_t bitmap[8]) {
  for (int i = 0; i < 8; i++) {
    for (int bit = 7; bit >= 0; bit--) {
      if (bitmap[i] & (1 << bit)) {
        printf("#");
      } else {
        printf("-");
      }
    }
    printf("\n");
  }
}

void animate_circle(uint8_t circle[8], int incr) {
  uint8_t* top3 = create_frame();
  top3[0] = (top3[0] | (1 << 3));
  printf("\033[2J\033[H");  // Clear screen
  print_ascii(top3);
  free(top3);
  usleep(incr);

  uint8_t* top4 = create_frame();
  top4[0] = (top4[0] | (1 << 3));
  top4[0] = (top4[0] | (1 << 4));
  printf("\033[2J\033[H");  // Clear screen
  print_ascii(top4);
  free(top4);
  usleep(incr);

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if (circle[i] & (128 >> j)) {
        uint8_t* nframe = create_frame();
        nframe[i] = (nframe[i] | (128 >> j));
        printf("\033[2J\033[H");  // Clear screen
        print_ascii(nframe);
        free(nframe);
        usleep(incr);
        break;
       
      }
    }
  
  }

  uint8_t* bottom4 = create_frame();
  bottom4[7] = (bottom4[7] | (1 << 4));
  printf("\033[2J\033[H");  // Clear screen
  print_ascii(bottom4);
  free(bottom4);
  usleep(incr);

  uint8_t* bottom3 = create_frame();
  bottom3[7] = (bottom3[7] | (1 << 3));
  printf("\033[2J\033[H");  // Clear screen
  print_ascii(bottom3);
  free(bottom3);
  usleep(incr);


  for (int i = 7; i >= 0; i--) {
      for (int j = 0; j < 8; j++) {
        if (circle[i] & (1 << j)) {
          uint8_t* nframe = create_frame();
          nframe[i] = (nframe[i] | (1 << j));
          printf("\033[2J\033[H");  // Clear screen
          print_ascii(nframe);
          free(nframe);
          usleep(incr);
          break;
        
        } 
      }
    }

}

uint8_t* create_frame() {
  uint8_t *new_frame = malloc(sizeof(uint8_t) * 8);
  for (int i = 0; i < 8; i++) {
    new_frame[i] = 0b00000000;
  }
  return new_frame;
}

uint8_t* edit_frame(uint8_t *frame, int x, int y, int trail_size) {
 
  for (int i = 0; i < trail_size; i++) {
    int xa = x;
    int ya = y;
    if (x < 0) {
      xa *= -1;
      ya = (ya - 8) * -1;
    }
    for (int j = 0; j < 8; j++) {
      if (circle[x - i] & (128 >> j)) {
        if (x < 0) {
          
        }
        frame[x - i] |= (128 >> j);
        
        break;
       
      }
    }
  } 
}


void printspaces(int num) {
  for (int i = 0; i < num; i++) {
    printf("  ");
  }
}
