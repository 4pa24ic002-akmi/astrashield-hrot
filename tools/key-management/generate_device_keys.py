#!/usr/bin/env python3
"""
AstraShield HRoT - Device Key Provisioning Tool
Generates and provisions device-specific cryptographic keys
"""

import argparse
import os
import json
from cryptography.hazmat.primitives.asymmetric import ed25519, rsa
from cryptography.hazmat.primitives import serialization, hashes
from cryptography import x509
from cryptography.x509.oid import NameOID
import datetime

def generate_device_keypair(device_id: str, output_dir: str):
    """Generate Ed25519 keypair for device authentication"""
    private_key = ed25519.Ed25519PrivateKey.generate()
    public_key = private_key.public_key()

    # Save private key
    priv_pem = private_key.private_bytes(
        encoding=serialization.Encoding.PEM,
        format=serialization.PrivateFormat.PKCS8,
        encryption_algorithm=serialization.NoEncryption()
    )

    pub_pem = public_key.public_bytes(
        encoding=serialization.Encoding.PEM,
        format=serialization.PublicFormat.SubjectPublicKeyInfo
    )

    os.makedirs(output_dir, exist_ok=True)

    with open(f'{output_dir}/{device_id}_device.key', 'wb') as f:
        f.write(priv_pem)

    with open(f'{output_dir}/{device_id}_device.pub', 'wb') as f:
        f.write(pub_pem)

    print(f'[AstraShield] Generated device keys for {device_id}')
    return private_key, public_key

def generate_manufacturing_ca(output_dir: str):
    """Generate Manufacturing CA for device attestation"""
    private_key = rsa.generate_private_key(public_exponent=65537, key_size=4096)

    subject = issuer = x509.Name([
        x509.NameAttribute(NameOID.COUNTRY_NAME, 'IN'),
        x509.NameAttribute(NameOID.ORGANIZATION_NAME, 'CDAC'),
        x509.NameAttribute(NameOID.COMMON_NAME, 'AstraShield Manufacturing CA'),
    ])

    cert = x509.CertificateBuilder().subject_name(
        subject
    ).issuer_name(
        issuer
    ).public_key(
        private_key.public_key()
    ).serial_number(
        x509.random_serial_number()
    ).not_valid_before(
        datetime.datetime.utcnow()
    ).not_valid_after(
        datetime.datetime.utcnow() + datetime.timedelta(days=3650)
    ).add_extension(
        x509.BasicConstraints(ca=True, path_length=None), critical=True
    ).sign(private_key, hashes.SHA3_256())

    os.makedirs(output_dir, exist_ok=True)

    with open(f'{output_dir}/manufacturing_ca.key', 'wb') as f:
        f.write(private_key.private_bytes(
            encoding=serialization.Encoding.PEM,
            format=serialization.PrivateFormat.TraditionalOpenSSL,
            encryption_algorithm=serialization.NoEncryption()
        ))

    with open(f'{output_dir}/manufacturing_ca.crt', 'wb') as f:
        f.write(cert.public_bytes(serialization.Encoding.PEM))

    print('[AstraShield] Generated Manufacturing CA')

def sign_device_cert(device_id: str, device_pubkey, ca_key, ca_cert, output_dir: str):
    """Sign device certificate with Manufacturing CA"""
    subject = x509.Name([
        x509.NameAttribute(NameOID.COUNTRY_NAME, 'IN'),
        x509.NameAttribute(NameOID.ORGANIZATION_NAME, 'CDAC'),
        x509.NameAttribute(NameOID.COMMON_NAME, f'AstraShield Device {device_id}'),
    ])

    cert = x509.CertificateBuilder().subject_name(
        subject
    ).issuer_name(
        ca_cert.subject
    ).public_key(
        device_pubkey
    ).serial_number(
        x509.random_serial_number()
    ).not_valid_before(
        datetime.datetime.utcnow()
    ).not_valid_after(
        datetime.datetime.utcnow() + datetime.timedelta(days=365)
    ).add_extension(
        x509.SubjectAlternativeName([x509.DNSName(f'{device_id}.astrashield.local')]),
        critical=False
    ).sign(ca_key, hashes.SHA3_256())

    with open(f'{output_dir}/{device_id}_device.crt', 'wb') as f:
        f.write(cert.public_bytes(serialization.Encoding.PEM))

    print(f'[AstraShield] Signed device certificate for {device_id}')

def main():
    parser = argparse.ArgumentParser(description='AstraShield Key Management Tool')
    parser.add_argument('--device-id', required=True, help='Device identifier')
    parser.add_argument('--output-dir', default='./keys', help='Output directory')
    parser.add_argument('--ca-key', help='CA private key path')
    parser.add_argument('--ca-cert', help='CA certificate path')
    args = parser.parse_args()

    # Generate device keys
    priv_key, pub_key = generate_device_keypair(args.device_id, args.output_dir)

    # If CA provided, sign device certificate
    if args.ca_key and args.ca_cert:
        with open(args.ca_key, 'rb') as f:
            ca_key = serialization.load_pem_private_key(f.read(), password=None)
        with open(args.ca_cert, 'rb') as f:
            ca_cert = x509.load_pem_x509_certificate(f.read())
        sign_device_cert(args.device_id, pub_key, ca_key, ca_cert, args.output_dir)
    else:
        print('[AstraShield] No CA provided - generating self-signed')
        generate_manufacturing_ca(args.output_dir)

if __name__ == '__main__':
    main()
