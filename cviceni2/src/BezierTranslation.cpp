/**
 * @file BezierTranslation.cpp
 * @author Student (login: ZHA0067)
 * @brief Evaluates Bezier spline positions, orientations, and continuity.
 */
#include "BezierTranslation.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

BezierTranslation::BezierTranslation(ControlPoints points)
    : controlPoints(std::move(points)) {
    if (controlPoints.size() < 4 || (controlPoints.size() - 1) % 3 != 0) {
        throw std::invalid_argument("A Bezier spline with n segments needs 3*n+1 control points.");
    }
}

const BezierTranslation::ControlPoints& BezierTranslation::getControlPoints() const {
    return controlPoints;
}

void BezierTranslation::moveControlPoint(size_t index, const glm::vec3& offset) {
    const auto& point = controlPoints[index];
    point->setPosition(point->getPosition() + offset);

    if (continuity != Continuity::C0) {
        adjustConnectedControlPoints(index, offset);
    }
}

size_t BezierTranslation::getSegmentCount() const {
    return (controlPoints.size() - 1) / 3;
}

void BezierTranslation::update(float deltaTime) {
    t += direction * 0.4f * deltaTime;
    const float end = static_cast<float>(getSegmentCount());

    if (t >= end) {
        t = end;
        direction = -1.0f;
    }
    else if (t <= 0.0f) {
        t = 0.0f;
        direction = 1.0f;
    }
}

glm::mat4 BezierTranslation::getMatrix() const {
    const size_t segment = std::min(static_cast<size_t>(t), getSegmentCount() - 1);
    const float localT = t - static_cast<float>(segment);
    const size_t firstPoint = 3 * segment;

    const glm::mat4 A(
        glm::vec4(-1.0f, 3.0f, -3.0f, 1.0f),
        glm::vec4(3.0f, -6.0f, 3.0f, 0.0f),
        glm::vec4(-3.0f, 3.0f, 0.0f, 0.0f),
        glm::vec4(1.0f, 0.0f, 0.0f, 0.0f)
    );
    const glm::mat4x3 B(
        controlPoints[firstPoint]->getPosition(),
        controlPoints[firstPoint + 1]->getPosition(),
        controlPoints[firstPoint + 2]->getPosition(),
        controlPoints[firstPoint + 3]->getPosition()
    );

    const glm::vec4 powers(localT * localT * localT, localT * localT, localT, 1.0f);
    const glm::vec3 position = powers * A * glm::transpose(B);

    const float u = 1.0f - localT;
    const glm::vec3 derivative =
        3.0f * u * u * (B[1] - B[0]) +
        6.0f * u * localT * (B[2] - B[1]) +
        3.0f * localT * localT * (B[3] - B[2]);
    const glm::vec3 tangent = direction * derivative;

    glm::mat4 matrix = glm::translate(glm::mat4(1.0f), position);
    if (glm::dot(tangent, tangent) > 0.00000001f) {
        const float horizontal = glm::length(glm::vec2(tangent));
        const float heading = (horizontal > 0.0f) ? std::atan2(tangent.y, tangent.x) : 0.0f;
        const float elevation = std::atan2(tangent.z, horizontal);

        matrix = glm::rotate(matrix, heading, glm::vec3(0.0f, 0.0f, 1.0f));
        matrix = glm::rotate(matrix, glm::half_pi<float>() - elevation, glm::vec3(0.0f, 1.0f, 0.0f));
    }
    return matrix;
}



BezierTranslation::Continuity BezierTranslation::getContinuity() const {
    return continuity;
}

void BezierTranslation::setContinuity(Continuity mode) {
    continuity = mode;
    const float ratio = (mode == Continuity::G1) ? 2.0f : 1.0f;
    for (size_t joint = 3; joint + 1 < controlPoints.size(); joint += 3) {
        const glm::vec3 center = controlPoints[joint]->getPosition();
        const glm::vec3 incoming = center - controlPoints[joint - 1]->getPosition();
        const glm::vec3 outgoing = (mode == Continuity::C0)
            ? glm::vec3(1.0f, -1.2f, 0.0f)
            : ratio * incoming;
        controlPoints[joint + 1]->setPosition(center + outgoing);
    }
}

void BezierTranslation::adjustConnectedControlPoints(size_t index, const glm::vec3& offset) {
    const float ratio = (continuity == Continuity::G1) ? 2.0f : 1.0f;
    for (size_t joint = 3; joint + 1 < controlPoints.size(); joint += 3) {
        const auto& previous = controlPoints[joint - 1];
        const auto& next = controlPoints[joint + 1];
        const glm::vec3 center = controlPoints[joint]->getPosition();

        if (index == joint) {
            previous->setPosition(previous->getPosition() + offset);
            next->setPosition(next->getPosition() + offset);
        }
        else if (index == joint - 1) {
            next->setPosition(center + ratio * (center - previous->getPosition()));
        }
        else if (index == joint + 1) {
            previous->setPosition(center - (next->getPosition() - center) / ratio);
        }
    }
}

