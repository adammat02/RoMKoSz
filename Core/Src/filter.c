/**
 * @file filter.c
 * @brief Implementacja filtrów i fuzji danych z czujników robota.
 */

#include "filter.h"
#include "math.h"
// #include <cmath>
#include "lsm6ds3tr.h"
#include "mecanum.h"

extern float MASS;   // main.c
extern float LENGTH; // main.c
extern float WIDTH;  // main.c
extern float RADIUS; // main.c

extern Encoder encoder2; // Enkoder na M2 RL
extern Encoder encoder3; // Enkoder na M3 RR
extern Encoder encoder1; // Enkoder na M1 FL
extern Encoder encoder4; // Enkoder na M4 FR

extern IMU_t IMU;

extern OdometryState odom;

void Filter_Init(Filter *f, float fr)
{
    /**
     * @brief Inicjalizuje strukturę filtru.
     * @param f Wskaźnik na strukturę filtru.
     * @param fr Częstotliwość próbkowania.
     */

    f->imu_state = (RobotState){0, 0, 0};
    f->enc_state = (RobotState){0, 0, 0};
    f->comp_state = (RobotState){0, 0, 0};

    f->f = fr;
    f->dt = 0;

    f->gz = 0;

    f->ax = 0;
    f->ay = 0;

    f->wfl = 0;
    f->wfr = 0;
    f->wrl = 0;
    f->wrr = 0;

    f->vx = 0;
    f->vy = 0;
}

int Update_Vel_Sam(Filter *f)
{
    /**
     * @brief Aktualizuje prędkości na podstawie danych z enkoderów.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    f->vx = f->wfl + f->wfr - f->wrl - f->wrr;
    f->vx *= RADIUS;
    f->vx /= 4;

    f->vy = - f->wfl + f->wfr + f->wrl - f->wrr;
    f->vy *= RADIUS;
    f->vy /= 4;

    f->dtheta = - f->wfl + f->wfr - f->wrl + f->wrr;
    f->dtheta *= RADIUS;
    f->dtheta /= 4*(LENGTH + WIDTH);

    return 0;
}

int Update_Imu_State(Filter *f)
{
    /**
     * @brief Aktualizuje stan na podstawie danych z IMU.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    int dx = f->ax * f->dt * f->dt / 2;
    int dy = f->ay * f->dt * f->dt / 2;
    int dtheta = f->gz * f->dt;

    f->imu_state.x = f->comp_state.x + dx;
    f->imu_state.y = f->comp_state.y + dy;
    f->imu_state.theta = f->comp_state.theta + dtheta;

    return 0;
}

int Update_Enc_State(Filter *f)
{
    /**
     * @brief Aktualizuje stan na podstawie danych z enkoderów.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    int dx = f->vx * f->dt;
    int dy = f->vy * f->dt;
    int dtheta = f->dtheta * f->dt;

    f->enc_state.x = f->comp_state.x + dx;
    f->enc_state.y = f->comp_state.y + dy;
    f->enc_state.theta = f->comp_state.theta + dtheta;

    return 0;
}

int Update_Comp_State(Filter *f)
{
    /**
     * @brief Aktualizuje stan komplementarny robota.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    f->comp_state.x = f->imu_weight.x * f->imu_state.x + f->enc_weight.x * f->enc_state.x;
    f->comp_state.y = f->imu_weight.y * f->imu_state.y + f->enc_weight.y * f->enc_state.y;
    f->comp_state.theta = f->imu_weight.theta * f->imu_state.theta + f->enc_weight.theta * f->enc_state.theta;

    return 0;
}

int Update_Sam(Filter *f)
{
    /**
     * @brief Aktualizuje wszystkie dane z czujników.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    Update_Gyr_Sam(f);
    Update_Acc_Sam(f);
    Update_Vel_Sam(f);
    Update_Enc_Sam(f);

    return 0;
}

int Update(Filter *f)
{
    /**
     * @brief Główny update filtru, wywołuje aktualizacje stanów jeśli upłynął czas próbkowania.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    int now = HAL_GetTick();
    float time_wait = now - f->last_update;
    time_wait *= 0.0000000125;

    if (time_wait > (1.0 / f->f))
    {
        f->last_update = now;
        Update_Sam(f);
        Update_Imu_State(f);
        Update_Enc_State(f);
        Update_Comp_State(f);
    }

    return 0;
}

int Update_Enc_Sam(Filter *f)
{
    /**
     * @brief Aktualizuje dane z enkoderów.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    float rot_fl = Get_Rotations(&encoder1);
    float rot_fr = Get_Rotations(&encoder4);
    float rot_rl = Get_Rotations(&encoder2);
    float rot_rr = Get_Rotations(&encoder3);

    rot_fl *= 2 * M_PI;
    rot_fr *= 2 * M_PI;
    rot_rl *= 2 * M_PI;
    rot_rr *= 2 * M_PI;

    f->wfl = (rot_fl - odom.prev_rot_FL) / f->dt;
    f->wfr = (rot_fr - odom.prev_rot_FR) / f->dt;
    f->wrl = (rot_rl - odom.prev_rot_RL) / f->dt;
    f->wrr = (rot_rr - odom.prev_rot_RR) / f->dt;

    return 0;
}

int Update_Gyr_Sam(Filter *f)
{
    /**
     * @brief Aktualizuje dane z żyroskopu.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    // float trash;

    f->gz = IMU.gz;

    f->gz *= M_PI;
    f->gz /= 180;

    return 0;
}

int Update_Acc_Sam(Filter *f)
{
    /**
     * @brief Aktualizuje dane z akcelerometru.
     * @param f Wskaźnik na strukturę filtru.
     * @return 0
     */

    // float trash;
    float g = 9.81;

    f->ax = IMU.ax;
    f->ay = IMU.ay;

    f->ax *= g;
    f->ay *= g;

    return 0;
}
