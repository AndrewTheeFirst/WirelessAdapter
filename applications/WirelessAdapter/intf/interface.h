struct wireless_interface{
    void (*pair)(const uint8_t* arg, size_t size);
    void (*start)(void);
    void (*send_data)(const uint8_t *data, size_t size);
    void (*stop)(void);
};

enum connection_status{
    UNPAIRED,
    PAIRING,
    PAIRED_DISCONNECTED,
    PAIRED_CONNECTED
};

extern struct wireless_interface wireless_intf;
extern enum connection_status conn_status;

// Here we will define any general functions that use the defined interfaces
// This could be sending special hash or beginning some connection sequence