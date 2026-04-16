# AGG 2.4 — Anti-Grain Geometry by Maxim Shemanarev
# Builds both static (agg) and shared (agg_shared) libraries.

set(AGG_SRC "${CMAKE_CURRENT_SOURCE_DIR}/src")

set(AGG_SOURCES
  ${AGG_SRC}/agg_arc.cpp
  ${AGG_SRC}/agg_arrowhead.cpp
  ${AGG_SRC}/agg_bezier_arc.cpp
  ${AGG_SRC}/agg_bspline.cpp
  ${AGG_SRC}/agg_color_rgba.cpp
  ${AGG_SRC}/agg_curves.cpp
  ${AGG_SRC}/agg_embedded_raster_fonts.cpp
  ${AGG_SRC}/agg_gsv_text.cpp
  ${AGG_SRC}/agg_image_filters.cpp
  ${AGG_SRC}/agg_line_aa_basics.cpp
  ${AGG_SRC}/agg_line_profile_aa.cpp
  ${AGG_SRC}/agg_rounded_rect.cpp
  ${AGG_SRC}/agg_sqrt_tables.cpp
  ${AGG_SRC}/agg_trans_affine.cpp
  ${AGG_SRC}/agg_trans_double_path.cpp
  ${AGG_SRC}/agg_trans_single_path.cpp
  ${AGG_SRC}/agg_trans_warp_magnifier.cpp
  ${AGG_SRC}/agg_vcgen_bspline.cpp
  ${AGG_SRC}/agg_vcgen_contour.cpp
  ${AGG_SRC}/agg_vcgen_dash.cpp
  ${AGG_SRC}/agg_vcgen_markers_term.cpp
  ${AGG_SRC}/agg_vcgen_smooth_poly1.cpp
  ${AGG_SRC}/agg_vcgen_stroke.cpp
  ${AGG_SRC}/agg_vpgen_clip_polygon.cpp
  ${AGG_SRC}/agg_vpgen_clip_polyline.cpp
  ${AGG_SRC}/agg_vpgen_segmentator.cpp
  # Controls
  ${AGG_SRC}/ctrl/agg_bezier_ctrl.cpp
  ${AGG_SRC}/ctrl/agg_cbox_ctrl.cpp
  ${AGG_SRC}/ctrl/agg_gamma_ctrl.cpp
  ${AGG_SRC}/ctrl/agg_gamma_spline.cpp
  ${AGG_SRC}/ctrl/agg_polygon_ctrl.cpp
  ${AGG_SRC}/ctrl/agg_rbox_ctrl.cpp
  ${AGG_SRC}/ctrl/agg_scale_ctrl.cpp
  ${AGG_SRC}/ctrl/agg_slider_ctrl.cpp
  ${AGG_SRC}/ctrl/agg_spline_ctrl.cpp
)

# Static library
add_library(agg STATIC ${AGG_SOURCES})
target_include_directories(agg PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(agg PRIVATE -w -fpermissive)

# Shared library
add_library(agg_shared SHARED ${AGG_SOURCES})
target_include_directories(agg_shared PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(agg_shared PRIVATE -w -fpermissive)
set_target_properties(agg_shared PROPERTIES
  OUTPUT_NAME agg
  POSITION_INDEPENDENT_CODE ON
)
