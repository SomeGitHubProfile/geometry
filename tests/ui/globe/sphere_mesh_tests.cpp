#include <catch2/catch_test_macros.hpp>

#include "../../../src/ui/globe_old/sphere_mesh.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <cmath>
#include <array>

using geometry::ui::globe::SphereMeshSettings;
using geometry::ui::globe::generate_sphere_mesh;

TEST_CASE("Sphere mesh has the expected number of vertices and indices") {
    const SphereMeshSettings settings{
        .sphere_latitude_segments = 6,
        .sphere_longitude_segments = 12,
        .parallel_count = 7,
        .meridian_count = 12,
        .line_segments = 64
    };

    const auto mesh = generate_sphere_mesh(settings);

    const std::size_t expected_surface_vertices =
        2 + 5 * 12;

    const std::size_t expected_surface_indices =
        6 * 12 * 5;

    const std::size_t expected_grid_vertices =
        2 * 64 * (7 + 12);

    REQUIRE(mesh.surface_vertices.size() == expected_surface_vertices);
    REQUIRE(mesh.surface_indices.size() == expected_surface_indices);
    REQUIRE(mesh.grid_line_vertices.size() == expected_grid_vertices);
}

TEST_CASE("Sphere mesh indices are within vertex bounds") {
    const auto mesh = generate_sphere_mesh();

    REQUIRE_FALSE(mesh.surface_indices.empty());

    for (const std::uint32_t index : mesh.surface_indices) {
        REQUIRE(index < mesh.surface_vertices.size());
    }
}

TEST_CASE("Sphere surface vertices lie on the configured radius") {
    constexpr float radius = 2.5F;

    const SphereMeshSettings settings{
        .radius = radius
    };

    const auto mesh = generate_sphere_mesh(settings);

    for (const auto& vertex : mesh.surface_vertices) {
        const auto& p = vertex.position;

        const float length = std::sqrt(
            p[0] * p[0]
            + p[1] * p[1]
            + p[2] * p[2]
        );

        REQUIRE(std::abs(length - radius) < 1e-5F);
    }
}

TEST_CASE("Sphere normals are unit vectors") {
    const auto mesh = generate_sphere_mesh();

    for (const auto& vertex : mesh.surface_vertices) {
        const auto& n = vertex.normal;

        const float length = std::sqrt(
            n[0] * n[0]
            + n[1] * n[1]
            + n[2] * n[2]
        );

        REQUIRE(std::abs(length - 1.0F) < 1e-5F);

        const auto& p = vertex.position;

        const float outward_dot =
            p[0] * n[0]
            + p[1] * n[1]
            + p[2] * n[2];

        REQUIRE(outward_dot > 0.0F);
    }
}

namespace {
    [[nodiscard]] std::array<float, 3> subtract(
        const std::array<float, 3>& lhs,
        const std::array<float, 3>& rhs
    )
    {
        return {
            lhs[0] - rhs[0],
            lhs[1] - rhs[1],
            lhs[2] - rhs[2]
        };
    }

    [[nodiscard]] std::array<float, 3> cross(
        const std::array<float, 3>& lhs,
        const std::array<float, 3>& rhs
    )
    {
        return {
            lhs[1] * rhs[2] - lhs[2] * rhs[1],
            lhs[2] * rhs[0] - lhs[0] * rhs[2],
            lhs[0] * rhs[1] - lhs[1] * rhs[0]
        };
    }

    [[nodiscard]] float dot(
        const std::array<float, 3>& lhs,
        const std::array<float, 3>& rhs
    )
    {
        return lhs[0] * rhs[0]
            + lhs[1] * rhs[1]
            + lhs[2] * rhs[2];
    }

}

TEST_CASE("Sphere triangles have outward winding")
{
    const auto mesh = generate_sphere_mesh();

    for (std::size_t i = 0; i < mesh.surface_indices.size(); i += 3) {
        const auto& first =
            mesh.surface_vertices[mesh.surface_indices[i]];

        const auto& second =
            mesh.surface_vertices[mesh.surface_indices[i + 1]];

        const auto& third =
            mesh.surface_vertices[mesh.surface_indices[i + 2]];

        const auto first_edge = subtract(
            second.position,
            first.position
        );

        const auto second_edge = subtract(
            third.position,
            first.position
        );

        const auto face_normal = cross(first_edge, second_edge);

        const std::array<float, 3> average_normal{
            first.normal[0] + second.normal[0] + third.normal[0],
            first.normal[1] + second.normal[1] + third.normal[1],
            first.normal[2] + second.normal[2] + third.normal[2]
        };

        REQUIRE(dot(face_normal, average_normal) > 0.0F);
    }
}

TEST_CASE("Sphere grid lies slightly outside the surface")
{
    const SphereMeshSettings settings{
        .radius = 2.0F,
        .grid_scale = 1.01F
    };

    const auto mesh = generate_sphere_mesh(settings);

    const float expected_radius =
        settings.radius * settings.grid_scale;

    REQUIRE_FALSE(mesh.grid_line_vertices.empty());

    for (const auto& point : mesh.grid_line_vertices) {
        const float length = std::sqrt(
            point[0] * point[0]
            + point[1] * point[1]
            + point[2] * point[2]
        );

        REQUIRE(std::abs(length - expected_radius) < 1e-5F);
    }
}

TEST_CASE("Sphere mesh rejects invalid settings")
{
    SECTION("Insufficient latitude segments")
    {
        SphereMeshSettings settings;
        settings.sphere_latitude_segments = 1;

        REQUIRE_THROWS_AS(
            generate_sphere_mesh(settings),
            std::invalid_argument
        );
    }

    SECTION("Insufficient longitude segments")
    {
        SphereMeshSettings settings;
        settings.sphere_longitude_segments = 2;

        REQUIRE_THROWS_AS(
            generate_sphere_mesh(settings),
            std::invalid_argument
        );
    }

    SECTION("Insufficient line segments")
    {
        SphereMeshSettings settings;
        settings.line_segments = 2;

        REQUIRE_THROWS_AS(
            generate_sphere_mesh(settings),
            std::invalid_argument
        );
    }

    SECTION("Invalid radius")
    {
        SphereMeshSettings settings;
        settings.radius = 0.0F;

        REQUIRE_THROWS_AS(
            generate_sphere_mesh(settings),
            std::invalid_argument
        );
    }

    SECTION("Invalid grid scale")
    {
        SphereMeshSettings settings;
        settings.grid_scale = 1.0F;

        REQUIRE_THROWS_AS(
            generate_sphere_mesh(settings),
            std::invalid_argument
        );
    }
}

TEST_CASE("Sphere mesh rejects an unrepresentable vertex index")
{
    SphereMeshSettings settings;

    settings.sphere_latitude_segments =
        std::numeric_limits<std::uint32_t>::max();

    settings.sphere_longitude_segments =
        std::numeric_limits<std::uint32_t>::max();

    REQUIRE_THROWS_AS(
        generate_sphere_mesh(settings),
        std::length_error
    );
}
