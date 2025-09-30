#include <stdlib.h>

typedef struct __attribute__((packed))
{
    /// @brief "DSUS" (server) / "DSUC" (client)"
    char magic[4];
    /// @brief 1001
    uint16_t protocol_version;
    /// @brief Length of packet without header
    uint16_t length;
    /// @brief Id of client or server. Should stay the same
    uint32_t sender_id;
    /// @brief See CH_MSG_.... Does not count to length
    uint32_t msg_type;
} chHeader;

const uint32_t CH_MSG_PROTOCOL_VERSION = 0x100000; // Protocol version information
const uint32_t CH_MSG_CONTROLLER_INFO = 0x100001;  // Information about connected controllers
const uint32_t CH_MSG_CONTROLLER_DATA = 0x100002;  // Actual controllers data
const uint32_t CH_MSG_MOTOR_INFO = 0x110001;       // (Unofficial) Information about controller motors
const uint32_t CH_MSG_MOTOR_RUMBLE = 0x110002;     // (Unofficial) Rumble controller motor

typedef struct __attribute__((packed))
{
} ch_Protocol_Req_Data;

/// @brief Max protocol version supported by server
typedef struct __attribute__((packed))
{
    uint16_t max_protocol_Version;
} ch_Protocol_Res_Data;

///////// COMMON START for INFO and DATA _RESPONSES_ //////////

/// @brief start of \ref CH_MSG_CONTROLLER_INFO and \ref CH_MSG_CONTROLLER_DATA
/// Length: 11 bytes!
typedef struct __attribute__((packed))
{
    uint8_t slot;
    /// @brief See SLOT_STATE...
    uint8_t slot_state;
    uint8_t device_model;
    uint8_t connection_type;
    uint8_t mac_address[6];
    uint8_t battery_level;
} ch_Controller_Res_Data;

const uint8_t SLOT_STATE_NOT_CONNECTED = 0;
const uint8_t SLOT_STATE_RESERVED = 1;
const uint8_t SLOT_STATE_CONNECTED = 2;

const uint8_t DEVICE_MODEL_NA = 0;
const uint8_t DEVICE_MODEL_PARTIAL_GYRO = 1;
const uint8_t DEVICE_MODEL_FULL_GYRO = 2;

const uint8_t CONNECTION_TYPE_NA = 0;
const uint8_t CONNECTION_TYPE_USB = 1;
const uint8_t CONNECTION_TYPE_BLUETOOTH = 2;

const uint8_t BATTERY_LEVEL_NA = 0x00;
const uint8_t BATTERY_LEVEL_DYING = 0x01;
const uint8_t BATTERY_LEVEL_LOW = 0x02;
const uint8_t BATTERY_LEVEL_MEDIUM = 0x03;
const uint8_t BATTERY_LEVEL_HIGH = 0x04;
const uint8_t BATTERY_LEVEL_FULL = 0x05;
const uint8_t BATTERY_LEVEL_CHARGING = 0xEE;
const uint8_t BATTERY_LEVEL_CHARGED = 0xEF;

////////// CONTROLLER INFO (Metadata) //////////

typedef struct __attribute__((packed)) // Request
{
    /// @brief Number of ports to report
    uint32_t amount_of_slots;
    /// @brief Array of slots to report. Zero based. Each value less than 4.
    /// Has \ref amount_of_slots elements
    uint8_t slots_to_report[];
} ch_Controller_Info_Req_Data;

typedef struct __attribute__((packed)) // Response
{
    ch_Controller_Res_Data controller_info;
    char zero_byte;
} ch_Controller_Info_Res_Data;

//////// CONTROLLER DATA (Actual input data) //////////

typedef struct __attribute__((packed)) // Request
{
    uint8_t registration_type; // See \ref REGISTRATION_TYPE_...
    uint8_t slot;
    uint8_t mac_address[6];
} ch_Controller_Data_Req_Data;

// Bitmask of actions you should take. Valid flags are 1 for slot-based registration,
// 2 for MAC-based registration, no bits (all set to 0) to subscribe to all controllers.
// NOTE: unclear

const uint8_t REGISTRATION_TYPE_SLOT = 1;
const uint8_t REGISTRATION_TYPE_MAC = 2;
const uint8_t REGISTRATION_TYPE_ALL = 0;

typedef float float32_t;

/**
 * All sticks use full 8-bit range (0-255). Set them to 128 for neutral value.
 * Analog buttons use full range as well. If button is not analog, report 0 for released and 255 for pressed states.
 */
typedef struct __attribute__((packed))
{
    uint8_t is_touch_active;
    uint8_t touch_id;
    uint16_t touch_x;
    uint16_t touch_y;
} ch_Touch_Data;

typedef struct __attribute__((packed))
{
    ch_Controller_Res_Data controller_info; // 11 bytes
    uint8_t is_connected;
    uint32_t packer_number; // for each client o12
    uint8_t buttons1;       // o16
    uint8_t buttons2;
    uint8_t button_home;
    uint8_t button_touch;
    uint8_t left_stick_x;  // plus rightwards
    uint8_t left_stick_y;  // PLUS UPWARDS!
    uint8_t right_stick_x; // plus rightwards
    uint8_t right_stick_y; // PLUS UPWARDS!
    uint8_t analog_dpad_left;
    uint8_t analog_dpad_down;
    uint8_t analog_dpad_right;
    uint8_t analog_dpad_up;
    uint8_t analog_y;
    uint8_t analog_b;
    uint8_t analog_a;
    uint8_t analog_x;
    uint8_t analog_R1;
    uint8_t analog_L1;
    uint8_t analog_R2;
    uint8_t analog_L2;
    ch_Touch_Data first_touch;
    ch_Touch_Data second_touch;
    uint64_t motion_timestamp_accelerometer;
    float32_t motion_accelerometer_x;
    float32_t motion_accelerometer_y;
    float32_t motion_accelerometer_z;
    float32_t gyroscope_pitch;
    float32_t gyroscope_yaw;
    float32_t gyroscope_roll;
} ch_Controller_Data_Res_Data;

// D-Pad Left, D-Pad Down, D-Pad Right, D-Pad Up, Options (?), R3, L3, Share (?)

const uint8_t BUTTONS1_DPAD_LEFT = 128;
const uint8_t BUTTONS1_DPAD_DOWN = 64;
const uint8_t BUTTONS1_DPAD_RIGHT = 32;
const uint8_t BUTTONS1_DPAD_UP = 16;
const uint8_t BUTTONS1_OPTIONS = 8;
const uint8_t BUTTONS1_R3 = 4;
const uint8_t BUTTONS1_L3 = 2;
const uint8_t BUTTONS1_SHARE = 1;

// Y, B, A, X, R1, L1, R2, L2
const uint8_t BUTTONS2_Y = 128;
const uint8_t BUTTONS2_B = 64;
const uint8_t BUTTONS2_A = 32;
const uint8_t BUTTONS2_X = 16;
const uint8_t BUTTONS2_R1 = 8;
const uint8_t BUTTONS2_L1 = 4;
const uint8_t BUTTONS2_R2 = 2;
const uint8_t BUTTONS2_L2 = 1;

const uint8_t MAX_TOTAL_PACKET_SIZE = sizeof(chHeader) + sizeof(ch_Controller_Data_Res_Data);