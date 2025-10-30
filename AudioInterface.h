// #include "vprint.h"
#include <iostream>
#include "portaudio.h"
#include <vector>
#include <map>
//#include "graph.h"

class AudioInterface
{
public:
    AudioInterface();
    ~AudioInterface();

    void init_devices(int sample_rate, int buffer_size, int input_device_id, int output_device_id);
    void scan_devices();
    bool turn_on(PaStreamCallback* callback);
    bool close_stream();
    void try_params();
    
    void* data;
    void pass_userdata(void *p_data)
    {
        data = p_data;
    };
    
    std::vector<PaDeviceInfo> device_infos;
    std::vector<std::string> output_device_names;
    std::map<std::string, int> input_ids;
    std::vector<std::string> input_device_names;
    std::map<std::string, int> output_ids;
    void set_param(bool is_capture, int dev_id);

//private:
    int sample_rate;
    int buffer_size;
    PaStreamParameters input_parameters;
    PaStreamParameters output_parameters;
    PaStream *stream;

};
