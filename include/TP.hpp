#ifndef TP_HPP
#define TP_HPP

class TP_1O {
    public:
        TP_1O(float alpha) {
            _y_old = y = 0.0;
            _alpha = 0.1; // default
            this->alpha(alpha);  // ruft unseren Setter auf mit dem
            // Übergebenen Parameter des Konstruktors
        }
        float alpha() {  // Getter
            return _alpha;
        }
        void alpha(float val) {  // Setter
            if (val>0.0 && val<=0.5) {
                _alpha = val;
            } else {
                printf("alpha out of range (0<alpha<=0.5): %f\n", val);
            }
        }
        void calc(float val) {
            y = val*_alpha + _y_old*(1-_alpha);
            _y_old = y;
        }
        float y;
    private:
        float _y_old;
        float _alpha;  // Koeffizienten b0=alpha und a1=1-alpha
};

#endif