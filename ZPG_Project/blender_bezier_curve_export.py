import bpy
import os

def export_bezier_curve(output_filepath):
    obj = bpy.context.active_object
    if obj is None or obj.type != 'CURVE':
        print("CHYBA: Vyberte v Blenderu Bezierovu krivku (Curve)!")
        return

    spline = obj.data.splines[0]
    points = spline.bezier_points
    matrix = obj.matrix_world

    def to_opengl(vec):
        # Stejný převod os jako u terénu: (X, Z, -Y)
        return (vec.x, vec.z, -vec.y)

    num_segments = len(points) if spline.use_cyclic_u else len(points) - 1

    with open(output_filepath, 'w') as out:
        out.write("#pragma once\n")
        out.write("#include <vector>\n")
        out.write("#include <array>\n")
        out.write("#include <glm/glm.hpp>\n\n")
        out.write("const std::vector<std::array<glm::vec3, 4>> trackSegments = {\n")

        for i in range(num_segments):
            p0 = points[i]
            p1 = points[(i + 1) % len(points)]

            b0 = to_opengl(matrix @ p0.co)
            b1 = to_opengl(matrix @ p0.handle_right)
            b2 = to_opengl(matrix @ p1.handle_left)
            b3 = to_opengl(matrix @ p1.co)

            out.write(f"    {{ glm::vec3({b0[0]:.5f}f, {b0[1]:.5f}f, {b0[2]:.5f}f), "
                      f"glm::vec3({b1[0]:.5f}f, {b1[1]:.5f}f, {b1[2]:.5f}f), "
                      f"glm::vec3({b2[0]:.5f}f, {b2[1]:.5f}f, {b2[2]:.5f}f), "
                      f"glm::vec3({b3[0]:.5f}f, {b3[1]:.5f}f, {b3[2]:.5f}f) }},\n")

        out.write("};\n")

    print(f"Uspech! Exportovano {num_segments} segmentu krivky do: {output_filepath}")

output_path = os.path.expanduser(r"C:\Users\OEM\Desktop\EB408\track_curve.h")
export_bezier_curve(output_path)