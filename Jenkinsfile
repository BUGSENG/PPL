// The Jenkins agent needs Autoconf, Automake, Libtool, GNU M4, make,
// C18 and C++20 compilers, and GMP 6.3.0 or later with its C++ interface.
pipeline {
    agent any

    options {
        skipDefaultCheckout()
        disableConcurrentBuilds()
    }

    parameters {
        string(name: 'JOBS', defaultValue: '20', description: 'Number of parallel make jobs')
    }

    stages {
        stage('Checkout') {
            steps {
                deleteDir()
                checkout scm
            }
        }
        stage('Bootstrap') {
            steps {
                sh 'autoreconf -fi'
            }
        }
        stage('Configure') {
            steps {
                sh '''
                    mkdir build
                    cd build
                    ../configure --enable-interfaces='c cxx' \
		                 --enable-check=quick \
                                 --disable-documentation \
                                 --disable-install-manuals \
                                 --without-strictdoc \
                                 --enable-cxx \
                                 --disable-ppl_lpsol \
                                 --disable-ppl_lcdd \
                                 --disable-ppl_pips
                '''
            }
        }
        stage('Build') {
            steps {
                sh '''
                    case "$JOBS" in
                        ''|*[!0-9]*|0*) echo 'JOBS must be a positive integer' >&2; exit 1 ;;
                    esac
                    make -C build -j "$JOBS"
                '''
            }
        }
        stage('Test') {
            steps {
                sh 'make -C build -j "$JOBS" check'
            }
        }
    }

    post {
        always {
            archiveArtifacts artifacts: 'build/config.log, build/**/test-suite.log, build/tests/**/*.log, build/interfaces/**/tests/**/*.log', allowEmptyArchive: true
        }
    }
}
