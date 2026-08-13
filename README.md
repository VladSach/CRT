# Chaos Ray Tracer
## Homework 11 - Shading 03
This was definetly the most consuming homework, in terms of both time and mental resource.

Besides some rewrites the biggest change in this homework is introduction of refractive materials.

Got tired of playing with the shadow bias for every scene so I've decided to apply adaptive bias method I've seen in Ray Tracing Gems
Though that in term created another big problem when I coudn't just tweak shadow bias to hide shadow terminator problem.
So I had to finally fix that too.

Also, image was full with broken pixels, which I assumed was the fault of ray-triangle intersection algorithm, so I've decided to swtich to Möller-Trumbore.
That didn't helped, forcing me to try Watertight algorithm, which did in fact helped but only with some images.

In short, **great homework**, really enjoyed learning that much new stuff.

| ![HW11 Scene 1](assets/showcase/hw11_0.png) | ![HW11 Scene 2](assets/showcase/hw11_1.png)
| ------- | ------- |
| Scene 1 | Scene 2 |

| ![HW11 Scene 3](assets/showcase/hw11_2.png) | ![HW11 Scene 4](assets/showcase/hw11_3.png)
| ------- | ------- |
| Scene 3 | Scene 4 |

| ![HW11 Scene 5](assets/showcase/hw11_4.png) | ![HW11 Scene 6](assets/showcase/hw11_5.png)
| ------- | ------- |
| Scene 5 | Scene 6 |

| ![HW11 Scene 7](assets/showcase/hw11_6.png) | ![HW11 Scene 8](assets/showcase/hw11_7.png)
| ------- | ------- |
| Scene 7 | Scene 8 |

| ![HW11 Scene 8](assets/showcase/hw11_8.png) |
| ------- |
| Scene 8 |
