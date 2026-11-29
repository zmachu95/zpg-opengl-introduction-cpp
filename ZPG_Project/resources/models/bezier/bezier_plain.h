/**
 * @file bezier_plain.h 
 *
 * @brief Plain model for testing Bezier curves
 *
 * @details  Command for rendering
 *           glDrawArrays(GL_TRIANGLES, 0, 6);
 *
 * @author Zdenek Machu (MAC0690)
 *
 * @year 2026
 **/

const float bezier_plain[] = {
    // [pos.x, pos.y, pos.z]  [norm.x, norm.y, norm.z]  [uv.u, uv.v]
    -150.00000f,  0.00000f, 150.00000f,   0.00000f,  1.00000f, -0.00000f,   0.00000f,  0.00000f,
    150.00000f,  0.00000f, 150.00000f,   0.00000f,  1.00000f, -0.00000f,   1.00000f,  0.00000f,
    150.00000f,  0.00000f, -150.00000f,   0.00000f,  1.00000f, -0.00000f,   1.00000f,  1.00000f,
    -150.00000f,  0.00000f, 150.00000f,   0.00000f,  1.00000f, -0.00000f,   0.00000f,  0.00000f,
    150.00000f,  0.00000f, -150.00000f,   0.00000f,  1.00000f, -0.00000f,   1.00000f,  1.00000f,
    -150.00000f,  0.00000f, -150.00000f,   0.00000f,  1.00000f, -0.00000f,   0.00000f,  1.00000f,
};
