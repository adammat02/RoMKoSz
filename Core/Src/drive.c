#include "drive.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

float normalize_angle(float angle)
{
  while (angle > 180.0f)
    angle -= 360.0f;
  while (angle < -180.0f)
    angle += 360.0f;
  return angle;
}

float calc_rotation_speed(float set_angle, float current_angle)
{
  float err = normalize_angle(set_angle - current_angle);
  float abs_err = fabsf(err);
  float speed = 0.0f;

  if (abs_err > 10.0f)
    speed = 90.0f;
  else if (abs_err > 1.0f)
    speed = 20.0f;
  else
    speed = 0.0f;

  if (err < 0)
    speed = -speed;

  return speed;
}

float calc_translation_speed(float set_position, float current_position)
{
  float err = fabsf(set_position - current_position);
  float speed = 0.0f;

  if (err > 0.1f)
    speed = 0.5f; // Maksymalna predkosc rotacji
  else if (err <= 0.1f && err > 0.02f)
    speed = 0.3f; // Predkosc rotacji dla wiekszych bledow
  else
    speed = 0.0f; // Minimalna predkosc rotacji

  if (set_position < current_position)
    speed = -speed; // Zmien kierunek rotacji

  return speed;
}

void obstacle_avoidance(
    float front_distance, float left_distance, float right_distance, int8_t *pow_x, int8_t *pow_y)
{
  if (front_distance < 15.0f)
  {
    if (*pow_x > 0)
      *pow_x = 0;
  }
  if (left_distance < 20.0f)
  {
    if (*pow_y > 0)
      *pow_y = 0;
  }
  if (right_distance < 20.0f)
  {
    if (*pow_y < 0)
      *pow_y = 0;
  }
}

uint8_t go_to_point(
    float des_x, float des_y,
    float *actual_x, float *actual_y, float *actual_fi,
    float *set_rot_speed, float *set_x_loc_speed,
    int32_t *x_out, int32_t *rot_out)
{
  static uint8_t rotation = 1;
  static uint8_t translation = 0;
  static float des_x_loc = 0.0f;
  static float des_fi = 0.0f;
  static float last_des_x = 0.0f;
  static float last_des_y = 0.0f;

  float actual_fi_deg = normalize_angle(*actual_fi * 180.0f / M_PI);
  float actual_x_loc = *actual_x * cosf(*actual_fi) + *actual_y * sinf(*actual_fi);

  if (des_x != last_des_x || des_y != last_des_y)
  {
    // Jesli zmieniono punkt docelowy, resetujemy stan
    rotation = 1;
    translation = 0;
    last_des_x = des_x;
    last_des_y = des_y;
  }

  if (rotation == 1)
  {
    des_fi = atan2(des_y - *actual_y, des_x - *actual_x) * 180.0f / M_PI;
    des_fi = normalize_angle(des_fi);
    *set_rot_speed = calc_rotation_speed(des_fi, actual_fi_deg);
    *x_out = 0;

    if (fabsf(normalize_angle(des_fi - actual_fi_deg)) < 1)
    {
      rotation = 0;
      translation = 1;
      des_x_loc = des_x * cosf(*actual_fi) + des_y * sinf(*actual_fi);
    }
  }
  else if (translation == 1)
  {
    *set_x_loc_speed = calc_translation_speed(des_x_loc, actual_x_loc);
    *set_rot_speed = calc_rotation_speed(des_fi, actual_fi_deg);

    if (fabsf(des_x_loc - actual_x_loc) < 0.02f)
    {
      translation = 0;
      rotation = 0;
    }
  }
  else
  {
    *x_out = 0;
    *rot_out = 0;
    return 1;
  }

  return 0;
}

uint8_t go_to_point_bug(
    float des_x, float des_y,
    float *actual_x, float *actual_y, float *actual_fi,
    float *set_rot_speed, float *set_x_loc_speed,
    int32_t *x_out, int32_t *rot_out,
    float dist_front, float dist_left, float dist_right)
{
  static uint8_t rotation = 1;
  static uint8_t translation = 0;
  static float des_x_loc = 0.0f;
  static float des_fi = 0.0f;
  static float last_des_x = 0.0f;
  static float last_des_y = 0.0f;

  static uint8_t obstacle_mode = 0;
  static uint8_t follow_left = 0;
  static uint8_t turning_90 = 0;
  static float target_fi_90 = 0.0f;

  const float wall_follow_dist = 25.0f;
  const float obstacle_thresh = 20.0f;

  float actual_fi_deg = normalize_angle(*actual_fi * 180.0f / M_PI);
  float actual_x_loc = *actual_x * cosf(*actual_fi) + *actual_y * sinf(*actual_fi);

  if (des_x != last_des_x || des_y != last_des_y)
  {
    // Nowy cel – resetuj wszystko
    rotation = 1;
    translation = 0;
    obstacle_mode = 0;
    last_des_x = des_x;                   ///NIE UŻYWANE
    last_des_y = des_y;                   ///NIE UŻYWANE
  }

  if (rotation == 1) // obracaj się
  {
    des_fi = atan2f(des_y - *actual_y, des_x - *actual_x) * 180.0f / M_PI; //wylicz kąt w strone celu
    des_fi = normalize_angle(des_fi);                                      // normalizuj kąt
    *set_rot_speed = calc_rotation_speed(des_fi, actual_fi_deg);            // zadaj prędkość kątową
    *x_out = 0;

    if (fabsf(normalize_angle(des_fi - actual_fi_deg)) < 1.0f) // jeśli kąt jest docelowym w przybliżeniu
    {
      rotation = 0;
      translation = 1;
      des_x_loc = des_x * cosf(*actual_fi) + des_y * sinf(*actual_fi);     // wylicz x docelowe
    }
  }
  else if (translation == 1) // przesuwaj się
  {
    // Jeśli napotkano przeszkodę z przodu
    if (!obstacle_mode && dist_front < obstacle_thresh)
    {
      obstacle_mode = 1;
      follow_left = (dist_left >= dist_right);
      target_fi_90 = normalize_angle(actual_fi_deg + (follow_left ? 90.0f : -90.0f));
      turning_90 = 1;
    }

    if (obstacle_mode)
    {
      if (turning_90)
      {
        *set_rot_speed = calc_rotation_speed(target_fi_90, actual_fi_deg);
        *x_out = 0.0f;
        if (fabsf(normalize_angle(target_fi_90 - actual_fi_deg)) < 1.0f)
        {
          turning_90 = 0;
          // Po obrocie przechodzimy do śledzenia ściany
        }
      }
      else //nie turning_90
      {
        float error = wall_follow_dist - (follow_left ? dist_right : dist_left);

        // Regulator śledzenia ściany (P)
        *set_rot_speed = -2.0f * error * (follow_left ? -1.0f : 1.0f);
        *x_out = 40;

        // Warunek powrotu na linię do celu (na prostą M-line)
        float dir_to_goal = atan2f(des_y - *actual_y, des_x - *actual_x);
        float heading_error = normalize_angle((dir_to_goal * 180.0f / M_PI) - actual_fi_deg);

        if (fabsf(heading_error) < 5.0f)
        {
          // Wracamy do normalnego trybu jazdy
          *set_rot_speed = 0.0f;
          obstacle_mode = 0;
          translation = 0;  //DODAŁEM
          rotation = 1;   // DODAŁEM
          *x_out = 0;
          *rot_out = 0;
          des_fi = atan2f(des_y - *actual_y, des_x - *actual_x);
          des_x_loc = des_x * cosf(*actual_fi) + des_y * sinf(*actual_fi);
        }
      }
    }
    else // nie omijam przeszkody
    {
      *set_x_loc_speed = calc_translation_speed(des_x_loc, actual_x_loc);
      *set_rot_speed = calc_rotation_speed(des_fi, actual_fi_deg);
      if (fabsf(des_x_loc - actual_x_loc) < 0.02f)
      {
        translation = 0;
        rotation = 0;
      }
    }
  }
  else //nie translacja i nie obracanie sie
  {
    *x_out = 0;
    *rot_out = 0;
    return 1;
  }

  return 0;
}

void autonomous_drive_taxi(
    float des_x, float des_y,
    float *odom_x, float *odom_y, float *odom_fi,
    float *set_rot_speed, float *set_x_loc_speed,
    int32_t *x_out, int32_t *rot_out,
    float dist_front) // dodaj parametr odległości do przeszkody z przodu
{
  static uint8_t phase = 0;
  static float last_des_x = 0.0f;
  static float last_des_y = 0.0f;
  static float taxi_target_y = 0.0f;
  uint8_t reached = 0;

  // Zerowanie fazy jeśli zmieni się cel w trakcie jazdy
  if (des_x != last_des_x || des_y != last_des_y)
  {
    phase = 0;
    last_des_x = des_x;
    last_des_y = des_y;
  }

  if (phase == 0) // Najpierw do X (Y aktualne)
  {
    static uint8_t first_entry = 1;
    if (first_entry)
    {
      taxi_target_y = *odom_y;
      first_entry = 0;
    }
    reached = go_to_point(
        des_x, taxi_target_y,
        odom_x, odom_y, odom_fi,
        set_rot_speed, set_x_loc_speed,
        x_out, rot_out);

    // Jeśli wykryto przeszkodę z przodu, przejdź do kolejnej fazy
    if (dist_front < 20.0f)
    {
      phase = 1;
      first_entry = 1;
    }
    else if (reached)
    {
      phase = 1;
      first_entry = 1;
    }
  }
  else if (phase == 1) // Potem do Y (X już docelowe)
  {
    reached = go_to_point(
        des_x, des_y,
        odom_x, odom_y, odom_fi,
        set_rot_speed, set_x_loc_speed,
        x_out, rot_out);

    // Jeśli wykryto przeszkodę z przodu, przejdź do kolejnej fazy
    if (dist_front < 20.0f)
    {
      phase = 2;
    }
    else if (reached)
      phase = 2;
  }
  else // Zatrzymaj się po dotarciu do celu
  {
    *x_out = 0;
    *rot_out = 0;
  }
}

