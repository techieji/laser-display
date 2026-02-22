#include <Servo.h>
#include <stdlib.h>
#include <math.h>

#define LASER PIN2
#define MOTORX PIN7
#define MOTORY PIN3    // TODO: determine this later

Servo servox;
Servo servoy;

struct Point {
  double x;
  double y;
};

void direct_write(struct Point p) {
  servoy.write(p.y);
  servox.write(p.x);
}

#define TSTEP 0.003
#define DELAY 0
void sweep(struct Point a, struct Point b) {   // Angle based
  double t = 0;
  while (t < 1) {
    //double tp = 3*t*t - 2*t*t*t;
    double tp = t;
    struct Point* c = add_free(mul(&a, 1-tp), mul(&b, tp));
    servox.write(c->x);
    servoy.write(c->y);
    free(c);
    t += TSTEP;
    delay(DELAY);
  }
}

struct Point* make_point(double x, double y) {
  struct Point* p = malloc(sizeof(struct Point));
  p->x = x;
  p->y = y;
  return p;
}

void load_current_pos(struct Point* p) {
  p->x = servox.read();
  p->y = servoy.read();
}

struct Point* add_free(struct Point* p1, struct Point* p2) {
  struct Point* ret = make_point(p1->x + p2->x, p1->y + p2->y);
  free(p1);
  free(p2);
  return ret;
}

struct Point* mul(struct Point* p1, double c) {
  return make_point(p1->x * c, p1->y * c);
}

enum ActionType {
  SWEEP, SEEK, SWEEP_DELTA, SEEK_DELTA
};
struct Action {
  enum ActionType type;
  struct Point position;
};

void execute_action(struct Action action) {
  switch (action.type) {
    case SWEEP: case SWEEP_DELTA: digitalWrite(LASER, HIGH); break;
    case SEEK: case SEEK_DELTA: digitalWrite(LASER, LOW); break;
  }
  struct Point current_pos;
  load_current_pos(&current_pos);
  switch (action.type) {
    case SWEEP: case SEEK:
      sweep(current_pos, action.position); break;
    //case SWEEP_DELTA: case SEEK_DELTA: sweep(current_pos, add_free(current_pos, action.position)); break;
  }
}

void setup() {
  // Initialize the built-in LED pin as an output
  pinMode(LASER, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  servox.attach(MOTORX);
  servoy.attach(MOTORY);
  digitalWrite(LASER, HIGH); // Turn the LED on
  servox.write(45);
  servoy.write(90);
}

struct Point array[132] {{0.244, -0.304}, {0.224, -0.316}, {0.2, -0.324}, {0.18, -0.336}, {0.156, -0.348}, {0.132, -0.356}, {0.108, -0.364}, {0.084, -0.372}, {0.06, -0.376}, {0.032, -0.38}, {0.008, -0.384}, {-0.024, -0.384}, {-0.052, -0.38}, {-0.08, -0.376}, {-0.104, -0.372}, {-0.124, -0.368}, {-0.144, -0.364}, {-0.164, -0.36}, {-0.184, -0.348}, {-0.208, -0.34}, {-0.228, -0.324}, {-0.252, -0.312}, {-0.276, -0.288}, {-0.3, -0.26}, {-0.32, -0.236}, {-0.336, -0.208}, {-0.352, -0.18}, {-0.364, -0.148}, {-0.376, -0.108}, {-0.384, -0.068}, {-0.388, -0.036}, {-0.392, -0.008}, {-0.396, 0.016}, {-0.396, 0.044}, {-0.396, 0.072}, {-0.396, 0.1}, {-0.396, 0.136}, {-0.396, 0.168}, {-0.396, 0.192}, {-0.392, 0.212}, {-0.392, 0.228}, {-0.388, 0.244}, {-0.38, 0.264}, {-0.372, 0.288}, {-0.36, 0.312}, {-0.344, 0.336}, {-0.336, 0.356}, {-0.32, 0.376}, {-0.308, 0.392}, {-0.3, 0.404}, {-0.292, 0.408}, {-0.284, 0.416}, {-0.272, 0.424}, {-0.26, 0.428}, {-0.244, 0.428}, {-0.228, 0.428}, {-0.208, 0.428}, {-0.188, 0.428}, {-0.168, 0.42}, {-0.14, 0.408}, {-0.116, 0.392}, {-0.092, 0.372}, {-0.068, 0.352}, {-0.044, 0.328}, {-0.024, 0.3}, {-0.004, 0.272}, {0.008, 0.248}, {0.028, 0.224}, {0.04, 0.2}, {0.056, 0.172}, {0.072, 0.14}, {0.088, 0.112}, {0.1, 0.084}, {0.112, 0.06}, {0.12, 0.04}, {0.132, 0.016}, {0.14, -0.012}, {0.144, -0.036}, {0.152, -0.064}, {0.156, -0.088}, {0.164, -0.108}, {0.168, -0.128}, {0.172, -0.14}, {0.176, -0.16}, {0.176, -0.176}, {0.18, -0.188}, {0.184, -0.204}, {0.184, -0.216}, {0.184, -0.224}, {0.188, -0.236}, {0.192, -0.252}, {0.192, -0.276}, {0.196, -0.296}, {0.2, -0.312}, {0.204, -0.328}, {0.204, -0.34}, {0.204, -0.348}, {0.204, -0.344}, {0.196, -0.312}, {0.184, -0.276}, {0.172, -0.244}, {0.16, -0.212}, {0.152, -0.18}, {0.14, -0.148}, {0.128, -0.116}, {0.124, -0.088}, {0.116, -0.064}, {0.116, -0.044}, {0.112, -0.024}, {0.112, -0.008}, {0.112, 0.012}, {0.112, 0.032}, {0.112, 0.06}, {0.112, 0.092}, {0.116, 0.128}, {0.124, 0.16}, {0.128, 0.184}, {0.132, 0.212}, {0.144, 0.236}, {0.156, 0.264}, {0.164, 0.292}, {0.176, 0.316}, {0.188, 0.34}, {0.2, 0.364}, {0.216, 0.38}, {0.232, 0.396}, {0.248, 0.408}, {0.268, 0.42}, {0.28, 0.428}, {0.292, 0.432}, {0.3, 0.432}, {0.304, 0.436}};

void loop() {
  // struct Point p;
  // for (int i = 0; i < 264; i++) {
  //   load_current_pos(&p);
  //   struct Point* p2 = add_free(mul(&array[i], 10), make_point(10, 10));
  //   sweep(p, *p2);
  //   free(p2);
  //   delay(15);
  // }
  // servox.write(100);
  // delay(500);
  // servox.write(0);
  // delay(500);
  //struct Point a = { 5, 40 };
  //struct Point b = { 10, 40 };
  // struct Point c = { 47, 0 };
  //sweep(a,b);
  //sweep(b,a);
  //sweep(c,a);
  //sweep(d,a);
  //direct_write(a);
  //direct_write(b);
  // servoy.write(1);
  // delay(1);
  // servoy.write(0);
  // delay(1);
  
  // servox.write(0);
  // delay(500);
  // servox.write(90);

  //digitalWrite(LASER, LOW);  // Turn the LED off
  //delay(500);                     // Wait for 1 second
}