FROM --platform=linux/amd64 ubuntu:24.04

ARG DEBIAN_FRONTEND=noninteractive
ENV TZ=Etc/UTC \
    LANG=C.UTF-8 \
    LC_ALL=C.UTF-8

RUN apt-get update && apt-get install -y --no-install-recommends \
        ca-certificates wget curl xz-utils file\
        vim less \
        git make cmake ninja-build \
        device-tree-compiler dfu-util \
        python3 python3-dev python3-pip python3-venv python3-setuptools python3-wheel \
        gcc g++ gcc-multilib g++-multilib gdb-multiarch \
        usbutils udev \
    && rm -rf /var/lib/apt/lists/*

ARG ZSDK_VERSION=1.0.0
ENV ZEPHYR_SDK_INSTALL_DIR=/opt/zephyr-sdk-${ZSDK_VERSION}
RUN cd /opt && \
    wget -q https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v${ZSDK_VERSION}/zephyr-sdk-${ZSDK_VERSION}_linux-x86_64_minimal.tar.xz && \
    tar xf zephyr-sdk-${ZSDK_VERSION}_linux-x86_64_minimal.tar.xz && \
    rm zephyr-sdk-${ZSDK_VERSION}_linux-x86_64_minimal.tar.xz && \
    /opt/zephyr-sdk-${ZSDK_VERSION}/setup.sh \
    -t arm-zephyr-eabi \
    -t x86_64-zephyr-elf \
    -t xtensa-espressif_esp32s3_zephyr-elf \
    -t xtensa-espressif_esp32_zephyr-elf \
    -h -c

ENV ZEPHYR_TOOLCHAIN_VARIANT=zephyr

ENV NRFUTIL_HOME=/opt/nrfutil
RUN curl -fsSL -o /usr/local/bin/nrfutil \
        https://files.nordicsemi.com/artifactory/swtools/external/nrfutil/executables/x86_64-unknown-linux-gnu/nrfutil && \
    chmod +x /usr/local/bin/nrfutil && \
    mkdir -p ${NRFUTIL_HOME}/logs && \
    nrfutil install device && \
    chmod -R a+rwX ${NRFUTIL_HOME}


ARG UNAME=dev
ARG UID=1000
ARG GID=1000

RUN if ! getent group ${GID} >/dev/null; then groupadd -g ${GID} ${UNAME}; fi && \
    if ! getent passwd ${UID} >/dev/null; then \
        useradd -m -u ${UID} -g ${GID} -s /bin/bash ${UNAME}; \
    else \
        existing=$(getent passwd ${UID} | cut -d: -f1); \
        usermod -l ${UNAME} -d /home/${UNAME} -m ${existing} || true; \
    fi
    
RUN usermod -aG dialout ${UNAME}

RUN mkdir -p /home/${UNAME}/.cmake/packages && \
    cp -r /root/.cmake/packages/* /home/${UNAME}/.cmake/packages/ 2>/dev/null || true && \
    chown -R ${UID}:${GID} /home/${UNAME}/.cmake

RUN echo 'export PS1="\[\033[01;32m\]docker\[\033[00m\]:\[\033[01;34m\]\w\[\033[00m\]\$ "' >> /home/${UNAME}/.bashrc && \
    echo '[ -f /workspace/.venv/bin/activate ] && . /workspace/.venv/bin/activate' >> /home/${UNAME}/.bashrc && \
    chown ${UID}:${GID} /home/${UNAME}/.bashrc

WORKDIR /workspace
USER ${UNAME}

COPY --chown=${UID}:${GID} entrypoint.sh /usr/local/bin/entrypoint.sh
RUN chmod +x /usr/local/bin/entrypoint.sh
ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]

CMD ["bash"]