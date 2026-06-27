#include <stdlib.h>
#include "config.h"
#include "chieftain.h"
#include "valhalla.h"


typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;

    int *chairs;     // 0 = livre, 1 = ocupado
    int *plates;     // 0 = livre, 1 = ocupado

    int eating_count;
    int total_to_eat;

    int finished_eating; // para barreira

    valhalla_t *valhalla;

} chieftain_t;

void chieftain_init(chieftain_t *self, valhalla_t *valhalla)
{
    /* TODO: Adicionar código aqui se necessário! */
    
    //
    pthread_mutex_init(&self->mutex, NULL);
    pthread_cond_init(&self->cond, NULL);

    self->chairs = calloc(config.table_size, sizeof(int));
    self->plates = calloc(config.table_size, sizeof(int));

    self->finished_eating = 0;
    self->total_to_eat = config.horde_size;

    //

    self->valhalla = valhalla;
    plog("[chieftain] Initialized\n");
}

int chieftain_acquire_seat_plates(chieftain_t *self, int berserker)
{
    /* TODO: Implementar! */

    //

    pthread_mutex_lock(&self->mutex);

    while (1) {
        for (int i = 0; i < config.table_size; i++) {

            if (self->chairs[i] != 0)
                continue;

            int left = (i - 1 + config.table_size) % config.table_size;
            int right = (i + 1) % config.table_size;

            // regra berserker (simplificada: evita vizinho ocupado)
            if (self->chairs[left] || self->chairs[right])
                continue;

            // tenta pegar dois pratos
            int p1 = i;
            int p2 = left;

            if (!self->plates[p1] && !self->plates[p2]) {

                self->plates[p1] = 1;
                self->plates[p2] = 1;
                self->chairs[i] = 1;

                pthread_mutex_unlock(&self->mutex);
                return i;
            }

            // tenta outra combinação
            p2 = right;
            if (!self->plates[p1] && !self->plates[p2]) {

                self->plates[p1] = 1;
                self->plates[p2] = 1;
                self->chairs[i] = 1;

                pthread_mutex_unlock(&self->mutex);
                return i;
            }
        }

        pthread_cond_wait(&self->cond, &self->mutex);
    }

    //
    return 1;
}

void chieftain_release_seat_plates(chieftain_t *self, int pos)
{
    /* TODO: Implementar! */
    //
    pthread_mutex_lock(&self->mutex);

    int left = (chair - 1 + config.table_size) % config.table_size;

    self->plates[chair] = 0;
    self->plates[left] = 0;
    self->chairs[chair] = 0;

    self->finished_eating++;

    pthread_cond_broadcast(&self->cond);

    pthread_mutex_unlock(&self->mutex);
}


god_t chieftain_get_god(chieftain_t *self)
{
    /* TODO: Implementar! O código abaixo deve ser modificado! */
    // god_t god = THOR;
    
    // return god;

    pthread_mutex_lock(&self->mutex);

    while (self->finished_eating < self->total_to_eat) {
        pthread_cond_wait(&self->cond, &self->mutex);
    }

    god_t god;

    while (1) {
        god = rand() % NUMBER_OF_GODS;

        // validar regra

        break;
    }

    pthread_mutex_unlock(&self->mutex);


}

void chieftain_finalize(chieftain_t *self)
{
    /* TODO: Adicionar código aqui se necessário! */

    plog("[chieftain] Finalized\n");
}
