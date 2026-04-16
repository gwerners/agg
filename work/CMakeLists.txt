set(AGG_EXAMPLES "${CMAKE_SOURCE_DIR}/agg_lib/examples")

# ── Launcher ─────────────────────────────────────────────────────────────────
add_executable(launcher ${CMAKE_CURRENT_SOURCE_DIR}/launcher.cpp)
target_link_libraries(launcher PRIVATE imgui raylib)
target_compile_options(launcher PRIVATE -Wno-unused-parameter)

# ── Resource generator ───────────────────────────────────────────────────────
add_executable(gen_resources ${CMAKE_CURRENT_SOURCE_DIR}/gen_resources.cpp)
target_link_libraries(gen_resources PRIVATE agg raylib)
target_compile_options(gen_resources PRIVATE -Wno-unused-parameter)

# Resource directory: passed as compile definition to all examples
set(AGG_RES_DIR "${CMAKE_SOURCE_DIR}/res")


# Common platform implementation
set(PLATFORM_SRC
  ${CMAKE_CURRENT_SOURCE_DIR}/agg_platform_raylib.cpp
)

# Helper sources from AGG examples
set(PARSE_LION    ${AGG_EXAMPLES}/parse_lion.cpp)
set(INTERACTIVE   ${AGG_EXAMPLES}/interactive_polygon.cpp)
set(MAKE_ARROWS   ${AGG_EXAMPLES}/make_arrows.cpp)
set(MAKE_GB_POLY  ${AGG_EXAMPLES}/make_gb_poly.cpp)

# Include paths: AGG examples dir (for pixel_formats.h, interactive_polygon.h)
# and work dir (for stb_image_write.h)
set(EXAMPLE_INCLUDES
  ${AGG_EXAMPLES}
  ${CMAKE_CURRENT_SOURCE_DIR}
)

# ── Macro to define an AGG example target ────────────────────────────────────
function(agg_example NAME)
  cmake_parse_arguments(EX "" "" "SOURCES;EXTRA" ${ARGN})

  if(NOT EX_SOURCES)
    set(EX_SOURCES ${AGG_EXAMPLES}/${NAME}.cpp)
  endif()

  add_executable(${NAME} ${EX_SOURCES} ${PLATFORM_SRC} ${EX_EXTRA})
  target_link_libraries(${NAME} PRIVATE agg imgui raylib)
  target_include_directories(${NAME} PRIVATE ${EXAMPLE_INCLUDES})
  target_compile_definitions(${NAME} PRIVATE AGG_RES_DIR="${AGG_RES_DIR}")
  target_compile_options(${NAME} PRIVATE -Wno-unused-but-set-variable -Wno-sign-compare -Wno-unused-variable -Wno-deprecated-declarations)
endfunction()

# ── Simple examples (no extra deps) ─────────────────────────────────────────
agg_example(aa_demo)
agg_example(aa_test)
agg_example(alpha_gradient)
agg_example(bezier_div)
agg_example(blend_color)
agg_example(blur)
agg_example(circles)
agg_example(component_rendering)
agg_example(conv_contour)
agg_example(conv_dash_marker)
agg_example(conv_stroke)
agg_example(gamma_correction)
agg_example(gamma_ctrl)
agg_example(gouraud)
agg_example(gouraud_mesh)
agg_example(gradient_focal)
agg_example(gradients)
agg_example(gradients_contour EXTRA ${MAKE_GB_POLY})
agg_example(graph_test)
agg_example(idea)
# agg_example(line_thickness)  # skip: agg_blur.h has typename bug with modern C++
agg_example(pattern_fill)
agg_example(polymorphic_renderer)
agg_example(raster_text)
agg_example(rasterizers)
agg_example(rasterizers2)
agg_example(rounded_rect)
agg_example(trans_polar)

# ── Examples needing parse_lion ──────────────────────────────────────────────
agg_example(lion            EXTRA ${PARSE_LION})
agg_example(lion_lens       EXTRA ${PARSE_LION})
agg_example(lion_outline    EXTRA ${PARSE_LION})
agg_example(multi_clip      EXTRA ${PARSE_LION})
agg_example(simple_blur     EXTRA ${PARSE_LION})
agg_example(alpha_mask      EXTRA ${PARSE_LION})
agg_example(alpha_mask2     EXTRA ${PARSE_LION})

# ── Examples needing interactive_polygon ─────────────────────────────────────
agg_example(bspline         EXTRA ${INTERACTIVE})
agg_example(scanline_boolean EXTRA ${INTERACTIVE})

# ── Examples needing parse_lion + interactive_polygon ────────────────────────
agg_example(perspective     EXTRA ${PARSE_LION} ${INTERACTIVE})

# ── Examples needing make_arrows / make_gb_poly ──────────────────────────────
agg_example(scanline_boolean2 EXTRA ${MAKE_ARROWS} ${MAKE_GB_POLY})
agg_example(alpha_mask3       EXTRA ${MAKE_ARROWS} ${MAKE_GB_POLY})

# ── Examples needing load_img (image files) ──────────────────────────────────
agg_example(image1)
agg_example(image_alpha)
agg_example(image_filters)
agg_example(image_filters2)
agg_example(image_fltr_graph)
agg_example(image_transforms)
agg_example(compositing)
agg_example(compositing2)
agg_example(line_patterns)
agg_example(line_patterns_clip)
agg_example(distortions)

# Image examples needing interactive_polygon
agg_example(image_perspective  EXTRA ${INTERACTIVE})
agg_example(image_resample     EXTRA ${INTERACTIVE})
agg_example(pattern_perspective EXTRA ${INTERACTIVE})
agg_example(pattern_resample   EXTRA ${INTERACTIVE})

# ── Flash rasterizer examples ────────────────────────────────────────────────
agg_example(flash_rasterizer)
agg_example(flash_rasterizer2)

# ── Other complex examples ───────────────────────────────────────────────────
agg_example(rasterizer_compound)
