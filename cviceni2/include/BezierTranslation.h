/**
 * @file BezierTranslation.h
 * @author Student (login: ZHA0067)
 * @brief Dynamic Bezier spline transformation with editable control points.
 */
#pragma once

#include <memory>
#include <vector>
#include "Translation.h"

class BezierTranslation : public Transformation {
public:
    using ControlPoints = std::vector<std::shared_ptr<Translation>>;
    enum class Continuity { C0, G1, C1 };

    explicit BezierTranslation(ControlPoints points);
    const ControlPoints& getControlPoints() const;
    Continuity getContinuity() const;
    void setContinuity(Continuity mode);
    void moveControlPoint(size_t index, const glm::vec3& offset);
    void update(float deltaTime);
    glm::mat4 getMatrix() const override;

private:
    void adjustConnectedControlPoints(size_t index, const glm::vec3& offset);
    size_t getSegmentCount() const;

    ControlPoints controlPoints;
    Continuity continuity = Continuity::C0;
    float t = 0.0f;
    float direction = 1.0f;
};
