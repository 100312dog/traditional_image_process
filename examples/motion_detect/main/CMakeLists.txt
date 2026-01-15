set(src_dirs        ./)

set(include_dirs    ./)

set(requires        dl_image)

set(embed_files     "dog1.jpg"  "dog2.jpg")

idf_component_register(SRC_DIRS ${src_dirs} INCLUDE_DIRS ${include_dirs} REQUIRES ${requires} EMBED_FILES ${embed_files})
