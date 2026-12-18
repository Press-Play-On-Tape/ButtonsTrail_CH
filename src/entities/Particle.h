/* Code lifted from NewBlocksOnTheKid by Kevin Bates.
 * Code concept from filmote thanks filmote
 * Pharap and MLXXXP helped too thanks!
 * 
 *  ARDUBOY FOREVER!
 * 
 * 
 */

struct Particle {

    private:

        int16_t x = 0;
        int16_t y = 0;
        int16_t velx = 0;                       // in 1/256 px a frame (fixed point: CHGame
        int16_t vely = 0;                       // has no FPU and the float library costs ~4 KB)
        uint8_t counterInit = 0;
        uint8_t counter = 0;
        uint8_t pSize = 1;

    public:

        static constexpr int16_t cF = 246;          // 0.96 of 256
        static constexpr int16_t gravity = 31;      // 0.12 of 256

        int16_t getX()                          { return this->x; }
        int16_t getY()                          { return this->y; }
        int8_t getCounter()                     { return this->counter; }
        uint8_t getSize()                       { return this->pSize; }

        void setX(int16_t val)                  { this->x = val; }
        void setY(int16_t val)                  { this->y = val; }
        void setCounter(int16_t val)            { this->counter = val; this->counterInit = val; }
        void setVelX(int16_t val)               { this->velx = val * 256; }
        void setVelY(int16_t val)               { this->vely = val * 256; }
        void setSize(uint8_t val)               { this->pSize = val; }

    public:

        void update() {


            // move your particle based on direction, whatever ..

            uint8_t boundL = 0;
            uint8_t boundR = 220;
            uint8_t maxR = 178;

            this->vely -= gravity * this->pSize;
            this->velx = (int32_t)this->velx * cF / 256;

            if (this->x > boundR - this->pSize ){
                this->x = boundR - this->pSize ;
                this->velx = -this->velx;
            }

            if (this->x < boundL) {
                this->x = boundL;
                this->velx = -this->velx;
            }

            if (this->y > maxR) { // above (below) board height - bottom of screen
                this->y = maxR;
                this->vely = 0;                     // (the original bounced at 0.000016 of the speed: a stop)

            }

            if (this->y < 0) { // below (above) board - top of screen
                this->vely = 0;
            }           

            this->x += this->velx / 256;            // (truncated towards zero, as the float version)
            this->y -= this->vely / 256;



            // shift size

            if (this->counter * 2 < counterInit) {
                if (this->pSize > 2) this->pSize = 2;
            }
            if (this->counter * 5 < counterInit) {
                if (this->pSize > 1) this->pSize = 1;
            }

            if (this->counter > 0) this->counter--;

        }

        bool render() {

            return (this->counter > 0);

        }

};