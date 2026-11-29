// WallclockUtils.cpp - Contains definition of functions regarding wall clock
// scenes.
//
// Coded by Zdenek Machu (MAC0690), October 2026

#include <others/WallclockUtils.h>

#include <chrono>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

#include <glm/ext/vector_float3.hpp>
#include <shaders/ShaderProgram.h>

/**
 * @brief Holds the name to shader transformation matrix controlling the seconds
 * pin.
 */
const std::string SECONDS_PIN_SHADER_MATRIX_NAME{"secondsPinTransformation"};

/**
 * @brief Holds the name to shader transformation matrix controlling the minutes
 * pin.
 */
const std::string MINUTES_PIN_SHADER_MATRIX_NAME{"minutesPinTransformation"};

/**
 * @brief Holds the name to shader transformation matrix controlling the hours
 * pin.
 */
const std::string HOURS_PIN_SHADER_MATRIX_NAME{"hoursPinTransformation"};

/**
 * @brief Gets the current system time.
 * @return time_t value with system time.
 */
static time_t getCurrentTime() {
    return std::chrono::system_clock::to_time_t(
            std::chrono::system_clock::now());
}

/**
 * @brief Converts time_t value to seconds.
 * @param value time_t value.
 * @return Seconds.
 */
static int convertTimeTtoSeconds(
        time_t value) {
    return value % 60;
}

/**
 * @brief Converts time_t value to minutes.
 * @param value time_t value.
 * @return Minutes.
 */
static int convertTimeTtoMinutes(
        time_t value) {
    return (value / 60) % 60;
}

/**
 * @brief Converts time_t value to hours.
 * @param value time_t value.
 * @return Hours.
 */
static int convertTimeTtoHours(
        time_t value) {
    return (value / 3600) % 60 + 1; // +1 due to UTC timezone
}

/**
 * @brief Gets rotation matrix for hours pin based on supplied values.
 * @param hours Current hours.
 * @param minutes Current minutes.
 * @param seconds Current seconds.
 * @return Rotation matrix.
 */
static glm::mat4 getHoursPinRotationMatrix(
        int hours, int minutes, int seconds) {
    float angle_deg = (float)360 / 12 * hours + (float)360 / (12 * 60) * minutes
                      + (float)360 / (12 * 60 * 60) * seconds;
    return glm::rotate(glm::mat4{1.0f}, glm::radians(angle_deg),
            glm::vec3{0.0f, 0.0f, -1.0f});
}

/**
 * @brief Gets rotation matrix for minutes pin based on supplied values.
 * @param minutes Current minutes.
 * @param seconds Current seconds.
 * @return Rotation matrix.
 */
static glm::mat4 getMinutesPinRotationMatrix(
        int minutes, int seconds) {
    float angle_deg =
            (float)360 / 60 * minutes + (float)360 / (60 * 60) * seconds;
    return glm::rotate(glm::mat4{1.0f}, glm::radians(angle_deg),
            glm::vec3{0.0f, 0.0f, -1.0f});
}

/**
 * @brief Gets rotation matrix for seconds pin based on supplied values.
 * @param seconds Current seconds.
 * @return Rotation matrix.
 */
static glm::mat4 getSecondsPinRotationMatrix(
        int seconds) {
    float angle_deg = (float)360 / 60 * seconds;
    return glm::rotate(glm::mat4{1.0f}, glm::radians(angle_deg),
            glm::vec3{0.0f, 0.0f, -1.0f});
}

void Wallclock::updateClock(
        ShaderProgram& shaderProgram) {
    time_t currentTime = getCurrentTime();
    int seconds = convertTimeTtoSeconds(currentTime);
    int minutes = convertTimeTtoMinutes(currentTime);
    int hours = convertTimeTtoHours(currentTime);

    shaderProgram.setSupplementalUniformMatrix(SECONDS_PIN_SHADER_MATRIX_NAME,
            getSecondsPinRotationMatrix(seconds));
    shaderProgram.setSupplementalUniformMatrix(MINUTES_PIN_SHADER_MATRIX_NAME,
            getMinutesPinRotationMatrix(minutes, seconds));
    shaderProgram.setSupplementalUniformMatrix(HOURS_PIN_SHADER_MATRIX_NAME,
            getHoursPinRotationMatrix(hours, minutes, seconds));
}
