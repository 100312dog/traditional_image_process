set(src_dirs        ./)

set(include_dirs    ./)

set(requires        dl_image quirc)

set(embed_files     "qrcode.jpg")

idf_component_register(SRC_DIRS ${src_dirs} INCLUDE_DIRS ${include_dirs} REQUIRES ${requires} EMBED_FILES ${embed_files})
