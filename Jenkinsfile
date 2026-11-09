// The Jenkins agent needs Autoconf, Automake, Libtool, GNU M4, make,
// C18 and C++20 compilers, and GMP 6.3.0 or later with its C++ interface.
pipeline {
    agent any

    options {
        buildDiscarder(logRotator(numToKeepStr: '5'))
        skipDefaultCheckout()
        disableConcurrentBuilds()
    }

    parameters {
        string(name: 'JOBS', defaultValue: '20', description: 'Number of parallel make jobs')
    }

    environment {
        BUILDDIR = "${WORKSPACE}/build"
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
                    mkdir "$BUILDDIR"
                    cd "$BUILDDIR"
                    "$WORKSPACE/configure" --enable-interfaces='c cxx' --enable-check=quick \
                        --disable-documentation --disable-install-manuals --without-strictdoc \
                        --disable-ppl_lpsol --disable-ppl_lcdd --disable-ppl_pips
                '''
            }
        }
        stage('Build') {
            steps {
                sh '''
                    case "$JOBS" in
                        ''|*[!0-9]*|0*) echo 'JOBS must be a positive integer' >&2; exit 1 ;;
                    esac
                    make -C "$BUILDDIR" -j "$JOBS"
                '''
            }
        }
//        stage('Test') {
//            steps {
//                sh 'make -C "$BUILDDIR" -j "$JOBS" check'
//            }
//        }
    }

    post {
        always {
            archiveArtifacts artifacts: 'build/config.log, build/**/test-suite.log, build/tests/**/*.log, build/interfaces/**/tests/**/*.log', allowEmptyArchive: true
        }

        failure {
            echo 'Build failed. Check archived artifacts for errors.'
        }
    }
}
