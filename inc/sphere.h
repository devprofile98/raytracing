#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "interval.h"
#include "vec3.h"
#include <memory>

class sphere : public hittable {
public:
  sphere(const point3 &center, double radius, std::shared_ptr<material> mat);

  bool hit(const ray &r, const interval &ray, hit_record &rec) const override;

private:
  point3 center;
  double radius;
  std::shared_ptr<material> mat;
};

#endif
