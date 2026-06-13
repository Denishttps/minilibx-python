from setuptools import setup

setup(
    name="minilibx-python",
    version="0.1.0",
    package_dir={"": "src"},
    packages=["pymlx"],
    package_data={
        "pymlx": ["lib/libmlx_wrapper.so"],
    },
)
