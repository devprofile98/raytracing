
#include "sphere.h"
#include "hittable.h"
#include "interval.h"
#include "ray.h"

void hit_record::set_face_normal(const ray &r, const vec3 &outward_normal) {
  // sets the hit recorf front face field
  front_face = dot(r.direction(), outward_normal) < 0;
  normal = front_face ? outward_normal : -outward_normal;
}

sphere::sphere(const point3 &center, double radius,
               std::shared_ptr<material> mat)
    : center(center), radius(std::fmax(0, radius)), mat(mat) {}

bool sphere::hit(const ray &r, const interval &ray, hit_record &rec) const {
  vec3 oc = center - r.origin();
  auto a = r.direction().length_squared();
  auto h = dot(r.direction(), oc);
  auto c = oc.length_squared() - radius * radius;

  auto discriminant = h * h - a * c;
  if (discriminant < 0)
    return false;

  auto sqrtd = std::sqrt(discriminant);

  // Find the nearest root that lies in the acceptable range.
  auto root = (h - sqrtd) / a;
  // if (root <= ray_tmin || ray_tmax <= root) {
  //   root = (h + sqrtd) / a;
  //   if (root <= ray_tmin || ray_tmax <= root)
  //     return false;
  // }
  if (!ray.surrounds(root)) {
    root = (h + sqrtd) / a;
    if (!ray.surrounds(root)) {
      return false;
    }
  }

  rec.t = root;
  rec.p = r.at(rec.t);
  vec3 outward_normal = (rec.p - center) / radius;
  rec.set_face_normal(r, outward_normal);

  rec.mat = mat;

  return true;
}
