#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
//#include "color.h"
//#include "ray.h"
//#include "vec3.h"
#include "color.h"
#include "ray.h"
#include "rtweekend.h"
#include "bvh.h"
#include "camera.h"
#include "constant_medium.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "quad.h"
#include "sphere.h"
#include "triangle.h"
#include "texture.h"
#include <memory>
//#include "vec3.h"
#include "objloader.h"

// #include <climits>
// #include <fstream>
// #include <cstdlib>
// #include <memory>
//#include <iostream>

// inline double random_double() {
//     static std::uniform_real_distribution<double> distribution(0.0, 1.0);
//     static std::mt19937 generator;
//     return distribution(generator);
// }

// // inline double random_double(double min, double max) {
// //     // Returns a random real in [min,max).
// //     return min + (max-min)*random_double();
// // }

// inline int random_int(int min, int max) {
//     // Returns a random integer in [min,max].
//     return int(random_double(min, max+1));
// }


//Takes in center of the sphere, the radius, and the ray. And returns true of there is a hit

// double hit_sphere(const point3& center, double radius, const ray& r) {
//     vec3 oc = center - r.origin();
//     auto a = r.direction().length_squared();
//     auto h = dot(r.direction(), oc);
//     auto c = oc.length_squared() - radius*radius;
//     auto discriminant = h*h - a*c;


//     //Make sure we do not render the sphere if it is behind us
//     if (discriminant < 0) {
//         return -1.0;
//     } else {
//         return (h - std::sqrt(discriminant)) / a;
//     }
// }
//It expects a number 0 - 1 that is a percentage of that color in the sphere

// color ray_color(const ray& r, const hittable& world) {
//     hit_record rec;
//     if (world.hit(r, interval(0, infinity), rec)) {
//         return 0.5 * (rec.normal + color(1,1,1));
//     }

color ray_color(const ray& r, const hittable& world) {
    hit_record rec;
    if (world.hit(r, interval(0, infinity), rec)) {
        return 0.5 * (rec.normal + color(1,1,1));
    }

    // if(world.hit(r, 0, -2, rec)){
    //     return color(0.2, 0.2,0.2);
    // }

    vec3 unit_direction = unit_vector(r.direction());
    auto a = 0.5*(unit_direction.y() + 1.0);
    return (1.0-a)*color(1.0, 1.0, 1.0) + a*color(0.5, 0.7, 1.0);
}

// int main() {
//     hittable_list world;

//     auto ground_material = make_shared<lambertian>(color(0.5, 0.5, 0.5));
//     world.add(make_shared<sphere>(point3(0,-1000,0), 1000, ground_material));

//     for (int a = -11; a < 11; a++) {
//         for (int b = -11; b < 11; b++) {
//             auto choose_mat = random_double();
//             point3 center(a + 0.9*random_double(), 0.2, b + 0.9*random_double());

//             if ((center - point3(4, 0.2, 0)).length() > 0.9) {
//                 shared_ptr<material> sphere_material;

//                 if (choose_mat < 0.8) {
//                     // diffuse
//                     auto albedo = color::random() * color::random();
//                     sphere_material = make_shared<lambertian>(albedo);
//                     world.add(make_shared<sphere>(center, 0.2, sphere_material));
//                 } else if (choose_mat < 0.95) {
//                     // metal
//                     auto albedo = color::random(0.5, 1);
//                     auto fuzz = random_double(0, 0.5);
//                     sphere_material = make_shared<metal>(albedo, fuzz);
//                     world.add(make_shared<sphere>(center, 0.2, sphere_material));
//                 } else {
//                     // glass
//                     sphere_material = make_shared<dielectric>(1.5);
//                     world.add(make_shared<sphere>(center, 0.2, sphere_material));
//                 }
//             }
//         }
//     }

//     auto material1 = make_shared<dielectric>(1.5);
//     world.add(make_shared<sphere>(point3(0, 1, 0), 1.0, material1));

//     auto material2 = make_shared<lambertian>(color(0.4, 0.2, 0.1));
//     world.add(make_shared<sphere>(point3(-4, 1, 0), 1.0, material2));

//     auto material3 = make_shared<metal>(color(0.7, 0.6, 0.5), 0.0);
//     world.add(make_shared<sphere>(point3(4, 1, 0), 1.0, material3));

//     camera cam;

//     cam.aspect_ratio      = 16.0 / 9.0;
//     cam.image_width       = 1200;
//     cam.samples_per_pixel = 1;
//     cam.max_depth         = 50;

//     cam.vfov     = 20;
//     cam.lookfrom = point3(13,2,3);
//     cam.lookat   = point3(0,0,0);
//     cam.vup      = vec3(0,1,0);

//     cam.defocus_angle = 0.6;
//     cam.focus_dist    = 10.0;

//     cam.render(world);
// }

//Previous main

int bouncing_spheres() {

    hittable_list world;

    // world.add(make_shared<sphere> (point3(1,0,2), 0.5));
    // world.add(make_shared<sphere> (point3(0,-100.5,-1), 100));
    // world.add(make_shared<sphere> (point3(-1,0,2),0.5));

    // auto material_left   = make_shared<metal>(color(0.8, 0.8, 0.8));
    // auto material_right  = make_shared<metal>(color(0.8, 0.6, 0.2));

    //dielectric glass material

    //dielectric glass material
    // auto material_left = make_shared<dielectric>(1.0 / 1.33);

    //fuzzy materaial
    //auto material_left   = make_shared<metal>(color(0.8, 0.8, 0.8), 0.3);
    //auto center2 = center + vec3(0, random_double(0,.5), 0);

    /* 
    world.add(make_shared<triangle> (
     point3(-1.0, 1.0, 4.0),
     point3(-1.0, -1.0, 4.0), 
     point3(1.0, -1.0,4.0)));
     */

    // auto R = std::cos(pi/4);

    // auto materialleft  = make_shared<lambertian>(color(0,0,1));
    // auto materialright = make_shared<lambertian>(color(1,0,0));

    // world.add(make_shared<sphere>(point3(-R, 0, -1), R, materialleft));
    // world.add(make_shared<sphere>(point3( R, 0, -1), R, materialright));




    //BELOW IS CODE THAT I ACTUALLY USE


    auto checker = make_shared<checker_texture>(0.32, color(.2, .3, .1), color(.9, .9, .9));
    world.add(make_shared<sphere>(point3(0,-1000,0), 1000, make_shared<lambertian>(checker)));

    auto material2 = make_shared<lambertian>(color(0.4, 0.2, 0.1));
    world.add(make_shared<sphere>(point3(-4, 1, 0), 1.0, material2));

    auto material3 = make_shared<metal>(color(0.7, 0.6, 0.5), 0.0);
    world.add(make_shared<sphere>(point3(4, 1, 0), 1.0, material3));

    world = hittable_list(make_shared<bvh_node>(world));













    auto material_ground = make_shared<lambertian>(color(0.8, 0.8, 0.0));
    auto material_center = make_shared<lambertian>(color(0.1, 0.2, 0.5));


    //dielectric glass material
    auto material_left = make_shared<dielectric>(1.5);
    auto material_bubble = make_shared<dielectric>(1.00 / 1.50);


    
    //fuzzy materaial
    auto material_right  = make_shared<metal>(color(0.8, 0.6, 0.2), 1.0);

    //Material for a triangle
    auto material_triangle = make_shared<lambertian>(color(1.0, 0.2, 0.2));

    //Center, Radius, Material

    //world.add(make_shared<sphere>(point3( 0.0, -100.5, 2), 100.0, material_ground));
    world.add(make_shared<sphere>(point3( 0.0,    1.0, 2.0),   0.5, material_center));
    world.add(make_shared<sphere>(point3(-1.0,    1.0, 2.0),   0.5, material_left));
    world.add(make_shared<sphere>(point3(-1.0,    1.0, 2.0), 0.4, material_bubble));
    world.add(make_shared<sphere>(point3( 1.0,    1.0, 2.0),   0.5, material_right));
    world.add(make_shared<triangle>(
        point3(-1.0, 1.0, -5),
        point3(-1.0, -1.0, -5), 
        point3(1.0, -1.0,-5), material_triangle));




    

    // point3 center(0, -0.15, 2);
    // point3 center2(0, 0.15, 2);
    // auto sphere_material = make_shared<lambertian>(color(0.1, 0.1, 0.1));

    // world.add(make_shared<sphere>(center, center2, 0.2, sphere_material));



    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth = 50;
    cam.background = color(0.70, 0.80, 1.00);

    //Camera position
    cam.vfov = 80;
    //Previous settings
    // cam.lookfrom = point3(0,0,4);
    // cam.lookat   = point3(0,0,-3.1);

    //Raising camera
    cam.lookfrom = point3(0,2,5);
    cam.lookat = point3(0,0,0);
    cam.vup      = vec3(0,1,0);
    cam.defocus_angle = 0; //Aperature
    cam.focus_dist    = 3.4;

    cam.render(world);
















//     // Image

//     auto aspect_ratio = 16.0 / 9.0;
//     int image_width = 1000;

//     // Calculate the image height, and ensure that it's at least 1.
//     int image_height = int(image_width / aspect_ratio);
//     image_height = (image_height < 1) ? 1 : image_height;

//     // Camera

//     auto focal_length = 1.0;
//     auto viewport_height = 2.0;
//     auto viewport_width = viewport_height * (double(image_width)/image_height);
//     auto camera_center = point3(0, 0, 0);

//     // Calculate the vectors across the horizontal and down the vertical viewport edges.
//     auto viewport_u = vec3(viewport_width, 0, 0);
//     auto viewport_v = vec3(0, -viewport_height, 0);

//     int mark, steven, three;

//     mark = steven = three = 0;


//     // World

//     hittable_list world;


//     // x y and z and then radius
//     world.add(make_shared<sphere>(point3(0,0,-1), 0.5));
//     world.add(make_shared<sphere>(point3(0,-100.5,-1), 100));
//     world.add(make_shared<sphere>(point3(0, 40, -1 ), 100));

//     // Calculate the horizontal and vertical delta vectors from pixel to pixel.
//     auto pixel_delta_u = viewport_u / image_width;
//     auto pixel_delta_v = viewport_v / image_height;

//     // Calculate the location of the upper left pixel.
//     auto viewport_upper_left = camera_center
//                              - vec3(0, 0, focal_length) - viewport_u/2 - viewport_v/2;
//     auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

//     // Render

//     std::ofstream image("image.ppm");

// image << "P3\n" << image_width << " " << image_height << "\n255\n";

//     for (int j = 0; j < image_height; j++) {
//         std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
//         for (int i = 0; i < image_width; i++) {
//             auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
//             auto ray_direction = pixel_center - camera_center;
//             ray r(camera_center, ray_direction);

//             color pixel_color = ray_color(r, world);;
//             write_color(image, pixel_color);
//         }
//     }

//     std::clog << "\rDone.                 \n";
//     // system("xdg-open image.ppm &");

//     image.close();

//     system("xdg-open image.ppm &");

    return 0;
}

void checkered_spheres() {
    hittable_list world;

    auto checker = make_shared<checker_texture>(0.32, color(.2, .3, .1), color(.9, .9, .9));

    world.add(make_shared<sphere>(point3(0,-10, 0), 10, make_shared<lambertian>(checker)));
    world.add(make_shared<sphere>(point3(0, 10, 0), 10, make_shared<lambertian>(checker)));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 20;
    cam.lookfrom = point3(13,2,3);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void earth() {
    auto earth_texture = make_shared<image_texture>("earthmap.jpg");
    auto earth_surface = make_shared<lambertian>(earth_texture);
    auto globe = make_shared<sphere>(point3(0,0,0), 2, earth_surface);

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 20;
    cam.lookfrom = point3(0,0,12);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(hittable_list(globe));
}

void earthTriangle() {
    hittable_list world;
    auto earth_texture = make_shared<image_texture>("earthmap.jpg");
    auto earth_surface = make_shared<lambertian>(earth_texture);
    // auto triangle = make_shared<triangle>(
    //     point3(-1.0, 1.0, -5),
    //     point3(-1.0, -1.0, -5), 
    //     point3(1.0, -1.0,-5), earth_surface);


    world.add(make_shared<triangle>(
        point3(-1.0, 1.0, 0),
        point3(-1.0, -1.0, 0), 
        point3(1.0, -1.0,0), earth_surface));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 800;
    cam.samples_per_pixel = 1000;
    cam.max_depth         = 50;
    //cam.background        = color(0.12,0.12,0.12);
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 30;
    cam.lookfrom = point3(0,0,4);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    // cam.render(hittable_list(triangle));
    cam.render(world);
}

void perlin_spheres() {
    hittable_list world;

    // auto pertext = make_shared<noise_texture>();
    auto pertext = make_shared<noise_texture>(4);
    world.add(make_shared<sphere>(point3(0,-1000,0), 1000, make_shared<lambertian>(pertext)));
    world.add(make_shared<sphere>(point3(0,2,0), 2, make_shared<lambertian>(pertext)));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 20;
    cam.lookfrom = point3(13,2,3);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void quads() {
    hittable_list world;

    // Materials
    auto left_red     = make_shared<lambertian>(color(1.0, 0.2, 0.2));
    auto back_green   = make_shared<lambertian>(color(0.2, 1.0, 0.2));
    auto right_blue   = make_shared<lambertian>(color(0.2, 0.2, 1.0));
    auto upper_orange = make_shared<lambertian>(color(1.0, 0.5, 0.0));
    auto lower_teal   = make_shared<lambertian>(color(0.2, 0.8, 0.8));

    // Quads
    world.add(make_shared<quad>(point3(-3,-2, 5), vec3(0, 0,-4), vec3(0, 4, 0), left_red));
    world.add(make_shared<quad>(point3(-2,-2, 0), vec3(4, 0, 0), vec3(0, 4, 0), back_green));
    world.add(make_shared<quad>(point3( 3,-2, 1), vec3(0, 0, 4), vec3(0, 4, 0), right_blue));
    world.add(make_shared<quad>(point3(-2, 3, 1), vec3(4, 0, 0), vec3(0, 0, 4), upper_orange));
    world.add(make_shared<quad>(point3(-2,-3, 5), vec3(4, 0, 0), vec3(0, 0,-4), lower_teal));

    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0.70, 0.80, 1.00);

    cam.vfov     = 80;
    cam.lookfrom = point3(0,0,9);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void simple_light() {
    hittable_list world;

    auto pertext = make_shared<noise_texture>(4);
    world.add(make_shared<sphere>(point3(0,-1000,0), 1000, make_shared<lambertian>(pertext)));
    world.add(make_shared<sphere>(point3(0,2,0), 2, make_shared<lambertian>(pertext)));

    auto difflight = make_shared<diffuse_light>(color(1,1,1));
    auto difflightOne = make_shared<diffuse_light>(color(0,0.22,0));
    world.add(make_shared<sphere>(point3(0,7,0), 2, difflightOne));
    world.add(make_shared<quad>(point3(3,1,-2), vec3(2,0,0), vec3(0,2,0), difflight));

    
//    auto difflight = make_shared<lambertian>(color(1.0, 0.2, 0.2));

    world.add(make_shared<triangle>(
        point3(-30.0, 4.0, 0.0),
        point3(-40.0, 0.0, 0.0), 
        point3(-20.0, 0.0,0.0), difflight));

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.background        = color(0,0,0);

    cam.vfov     = 20;
    cam.lookfrom = point3(26,3,6);
    cam.lookat   = point3(0,2,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void cornell_box() {
    hittable_list world;

    auto red   = make_shared<lambertian>(color(.65, .05, .05));
    auto white = make_shared<lambertian>(color(.73, .73, .73));
    auto green = make_shared<lambertian>(color(.12, .45, .15));
    auto light = make_shared<diffuse_light>(color(15, 15, 15));

    world.add(make_shared<quad>(point3(555,0,0), vec3(0,555,0), vec3(0,0,555), green));
    world.add(make_shared<quad>(point3(0,0,0), vec3(0,555,0), vec3(0,0,555), red));
    world.add(make_shared<quad>(point3(343, 554, 332), vec3(-130,0,0), vec3(0,0,-105), light));
    world.add(make_shared<quad>(point3(0,0,0), vec3(555,0,0), vec3(0,0,555), white));
    world.add(make_shared<quad>(point3(555,555,555), vec3(-555,0,0), vec3(0,0,-555), white));
    world.add(make_shared<quad>(point3(0,0,555), vec3(555,0,0), vec3(0,555,0), white));

    // world.add(box(point3(130, 0, 65), point3(295, 165, 230), white));
    // world.add(box(point3(265, 0, 295), point3(430, 330, 460), white));
        shared_ptr<hittable> box1 = box(point3(0,0,0), point3(165,330,165), white);
    box1 = make_shared<rotate_y>(box1, 15);
    box1 = make_shared<translate>(box1, vec3(265,0,295));
    world.add(box1);

    shared_ptr<hittable> box2 = box(point3(0,0,0), point3(165,165,165), white);
    box2 = make_shared<rotate_y>(box2, -18);
    box2 = make_shared<translate>(box2, vec3(130,0,65));
    world.add(box2);

    

    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 600;
    cam.samples_per_pixel = 200;
    cam.max_depth         = 50;
    cam.background        = color(0,0,0);

    cam.vfov     = 40;
    cam.lookfrom = point3(278, 278, -800);
    cam.lookat   = point3(278, 278, 0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void cornell_smoke() {
    hittable_list world;

    auto red   = make_shared<lambertian>(color(.65, .05, .05));
    auto white = make_shared<lambertian>(color(.73, .73, .73));
    auto green = make_shared<lambertian>(color(.12, .45, .15));
    auto light = make_shared<diffuse_light>(color(7, 7, 7));

    world.add(make_shared<quad>(point3(555,0,0), vec3(0,555,0), vec3(0,0,555), green));
    world.add(make_shared<quad>(point3(0,0,0), vec3(0,555,0), vec3(0,0,555), red));
    world.add(make_shared<quad>(point3(113,554,127), vec3(330,0,0), vec3(0,0,305), light));
    world.add(make_shared<quad>(point3(0,555,0), vec3(555,0,0), vec3(0,0,555), white));
    world.add(make_shared<quad>(point3(0,0,0), vec3(555,0,0), vec3(0,0,555), white));
    world.add(make_shared<quad>(point3(0,0,555), vec3(555,0,0), vec3(0,555,0), white));

    shared_ptr<hittable> box1 = box(point3(0,0,0), point3(165,330,165), white);
    box1 = make_shared<rotate_y>(box1, 15);
    box1 = make_shared<translate>(box1, vec3(265,0,295));

    shared_ptr<hittable> box2 = box(point3(0,0,0), point3(165,165,165), white);
    box2 = make_shared<rotate_y>(box2, -18);
    box2 = make_shared<translate>(box2, vec3(130,0,65));

    world.add(make_shared<constant_medium>(box1, 0.01, color(0,0,0)));
    world.add(make_shared<constant_medium>(box2, 0.01, color(1,1,1)));

    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 600;
    cam.samples_per_pixel = 200;
    cam.max_depth         = 50;
    cam.background        = color(0,0,0);

    cam.vfov     = 40;
    cam.lookfrom = point3(278, 278, -800);
    cam.lookat   = point3(278, 278, 0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void final_scene(int image_width, int samples_per_pixel, int max_depth) {
    hittable_list boxes1;
    auto ground = make_shared<lambertian>(color(0.48, 0.83, 0.53));

    int boxes_per_side = 20;
    for (int i = 0; i < boxes_per_side; i++) {
        for (int j = 0; j < boxes_per_side; j++) {
            auto w = 100.0;
            auto x0 = -1000.0 + i*w;
            auto z0 = -1000.0 + j*w;
            auto y0 = 0.0;
            auto x1 = x0 + w;
            auto y1 = random_double(1,101);
            auto z1 = z0 + w;

            boxes1.add(box(point3(x0,y0,z0), point3(x1,y1,z1), ground));
        }
    }

    hittable_list world;

    world.add(make_shared<bvh_node>(boxes1));

    auto light = make_shared<diffuse_light>(color(7, 7, 7));
    world.add(make_shared<quad>(point3(123,554,147), vec3(300,0,0), vec3(0,0,265), light));

    auto center1 = point3(400, 400, 200);
    auto center2 = center1 + vec3(30,0,0);
    auto sphere_material = make_shared<lambertian>(color(0.7, 0.3, 0.1));
    world.add(make_shared<sphere>(center1, center2, 50, sphere_material));

    world.add(make_shared<sphere>(point3(260, 150, 45), 50, make_shared<dielectric>(1.5)));
    world.add(make_shared<sphere>(
        point3(0, 150, 145), 50, make_shared<metal>(color(0.8, 0.8, 0.9), 1.0)
    ));

    auto boundary = make_shared<sphere>(point3(360,150,145), 70, make_shared<dielectric>(1.5));
    world.add(boundary);
    world.add(make_shared<constant_medium>(boundary, 0.2, color(0.2, 0.4, 0.9)));
    boundary = make_shared<sphere>(point3(0,0,0), 5000, make_shared<dielectric>(1.5));
    world.add(make_shared<constant_medium>(boundary, .0001, color(1,1,1)));

    auto emat = make_shared<lambertian>(make_shared<image_texture>("earthmap.jpg"));
    world.add(make_shared<sphere>(point3(400,200,400), 100, emat));
    auto pertext = make_shared<noise_texture>(0.2);
    world.add(make_shared<sphere>(point3(220,280,300), 80, make_shared<lambertian>(pertext)));

    hittable_list boxes2;
    auto white = make_shared<lambertian>(color(.73, .73, .73));
    int ns = 1000;
    for (int j = 0; j < ns; j++) {
        boxes2.add(make_shared<sphere>(point3::random(0,165), 10, white));
    }

        world.add(make_shared<triangle>(
        point3(40.0, 420.0, 120.0),
        point3(40.0, 220.0, 120.0), 
        point3(200.0, 220.0,120.0), emat));



    world.add(make_shared<translate>(
        make_shared<rotate_y>(
            make_shared<bvh_node>(boxes2), 15),
            vec3(-100,270,395)
        )
    );

    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = image_width;
    cam.samples_per_pixel = samples_per_pixel;
    cam.max_depth         = max_depth;
    cam.background        = color(0,0,0);

    cam.vfov     = 40;
    cam.lookfrom = point3(478, 278, -600);
    cam.lookat   = point3(278, 278, 0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

void testLoader(){

    //auto light = make_shared<diffuse_light>(color(7, 7, 7));
    // auto green = make_shared<diffuse_light>(color(0, 4, 0));
    // auto brown = make_shared<lambertian>(
    // color(0.55, 0.28, 0.12));

    auto chess = make_shared<checker_texture>(
        5.0, 
        color(0.03, 0.24,0.27),
        color(0.9, 0.9,0.9) 
    );
    auto perlin = make_shared<noise_texture>(4.0);
    auto finalPerlin = make_shared<lambertian>(perlin);

    auto glass = make_shared<dielectric>(1.5);

    auto floor = make_shared<lambertian>(chess);

    auto pinkLight = make_shared<diffuse_light>(color(1.0,0.25,0.45) * 2.0);


 

    auto light = make_shared<diffuse_light>(
        //color(4, 7, 15)
        color(8,8,8)
    );

    //Teddy
    //hittable_list world =TestLoadObj("T-Rex.obj", green);
    hittable_list world =TestLoadObj("teddyBear.obj", glass);
    world = hittable_list(make_shared<bvh_node>(world));
    std::cerr << "Objects in world: " << world.objects.size() << "\n";

    // world.add(make_shared<quad>(
    //     point3(-12, -15, -25),
    //     vec3(24, 0, 0),
    //     vec3(0, 30, 0),
    //     pinkLight
    // ));

    //perlin noiseball
    world.add(make_shared<sphere>(
        point3(-21,-2,0), 4, finalPerlin
    ));

    //floor
    world.add(make_shared<quad>(
        point3(-50, -20, 50),
        vec3(100, 0, 0),
        vec3(0, 0, -100),
        floor
    ));

     // Overhead light
    world.add(make_shared<quad>(
        point3(-25, 30, -10),
        vec3(30, 0, 0),
        vec3(0, 0, 30),
        pinkLight
    ));

    auto cool = make_shared<diffuse_light>(
        color(0.85,0.90,1.0) * 2.0
    );

    auto warm = make_shared<diffuse_light>(
        color(1.0, 0.65,0.35) * 5.0
    );

    auto fill = make_shared<diffuse_light>(
        color(3,3,3)
    );

    auto neutral = make_shared<diffuse_light>(
        color(1.0,0.95,0.85)*2.0
    );

    auto warmLight = make_shared<quad>(
        point3(-45, -10, 35),
        vec3(20, 0, 20),
        vec3(0, 45, 0),
        warm
    );

    auto coolLight = make_shared<quad>(
        point3(-25, 45, -15),
        vec3(50, 0, 0),
        vec3(0, 0, 40),
        cool
    );
    // world.add(warmLight);
    // world.add(coolLight);

    auto mainLight = make_shared<quad>(
        point3(-40, -30, 90),
        vec3(80, 0, 0),
        vec3(0, 80, 0),
        fill
    );

    world.add(mainLight);

    auto orange = make_shared<lambertian>(
        color(1.0,0.35,0.05)
    );

    //motion blur
    world.add(make_shared<sphere>(
        point3(-19,-12,0),
        point3(-16,-12,0),
        3.0,
        orange
    ));

    auto smoke = make_shared<sphere>(
        point3(22, 3, 0), 4, glass
    );

    world.add(make_shared<constant_medium>(
        smoke,
        0.4,
        color(0.65,0.3,0.9)
    ));

    // Overhead light
    // world.add(make_shared<quad>(
        // point3(-25, 30, -10),
        // vec3(30, 0, 0),
        // vec3(0, 0, 30),
        // light
    // ));

    


    //Earth     
    auto earth_texture = make_shared<image_texture>("earthmap.jpg");
    auto earth_surface = make_shared<lambertian>(earth_texture);
    auto globe = make_shared<sphere>(point3(-25,15,-10), 10, earth_surface);
    world.add(globe);
   


    //Flower triangle
    auto flower_texture = make_shared<image_texture>("flower.jpg");
    auto flower_surface = make_shared<diffuse_light>(flower_texture);



    world.add(make_shared<triangle>(
        point3(12, -10, 5),
        point3(12, -22, 5), 
        point3(24, -22,5), 
        flower_surface));

    //Metal
    auto emerald = make_shared<metal>(
        color(0.3137, 0.7843, 0.4706),0.05
    );

    auto coolerCirlce = make_shared<sphere>(
        point3(19,17,0), 7, emerald
    );

    world.add(coolerCirlce);



    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 1600;
    cam.samples_per_pixel = 2000;
    cam.max_depth         = 50;
    //cam.background        = color(0, 0, 0);
    cam.background = color(0.30, 0.50, 0.80);
    cam.vfov     = 40;
    cam.lookfrom = point3(0,  0, 75);
    cam.lookat   = point3(0, 0, 0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0;

    cam.render(world);
}

int main() {
    switch (12){
        case 1: bouncing_spheres();  break;
        case 2: checkered_spheres(); break;
        case 3: earth(); break;
        case 4: perlin_spheres(); break;
        case 5: quads(); break;
        case 6: simple_light(); break;
        case 7: cornell_box(); break;
        case 8: cornell_smoke(); break;
        //Width, Sample, Max Depth
        case 9:  final_scene(800, 10000, 40); break;
        case 10: earthTriangle(); break;
        case 11: final_scene(400,   250,  4); break;
        case 12: testLoader(); break;
    }
}